/*
 * adventures_with_ip.c
 *
 * Main source file. Contains main() and menu() functions.
 */
#include "adventures_with_ip.h"
#include "collision_audio_samples.h"
#include "warning_audio_samples.h"
#include "xtime_l.h"
#include "xil_mmu.h"
#include <math.h>

#define sev() __asm__("sev")
#define COMM_VAL (*(volatile unsigned long *)(0xFFFF0000))

// generating a tone for now
#define SAMPLE_RATE 48000
#define TONE_FREQ   440.0   // A note
#define AMPLITUDE   20000

// sharing commands between core0 and core1
#define AUDIO_IDLE 0
#define AUDIO_COLLISION 1
#define AUDIO_WARNING 2
#define AUDIO_ACK 3
#define AUDIO_READY 4

XIicPs Iic;
int is_playback = 0;

// plays collision audio
void play_collision_audio(void){
    for (uint32_t i = 0; i < stored_collision_samples_len; i++) {
        int16_t s = stored_collision_samples[i];

        Xil_Out32(I2S_DATA_TX_L_REG, (u32)s);
        Xil_Out32(I2S_DATA_TX_R_REG, (u32)s);

        usleep(21);   // rough 48 kHz pacing for testing
    }
}

// plays warning audio
void play_warning_audio(void){
	while(COMM_VAL == AUDIO_WARNING) {
		for (uint32_t i = 0; i < stored_warning_samples_len; i++) {

			if (COMM_VAL != AUDIO_WARNING)
				return;

			int16_t s = stored_warning_samples[i];

			Xil_Out32(I2S_DATA_TX_L_REG, (u32)s);
			Xil_Out32(I2S_DATA_TX_R_REG, (u32)s);

			usleep(21);   // rough 48 kHz pacing for testing
		}
	}
}

// just play a tone
void audio_poll(void){
	float phase = 0.0f;
	float phase_inc = 2.0f * 3.14159265f * TONE_FREQ / SAMPLE_RATE;

	while(1){
//		usleep(21); // ~48kHz

		if (COMM_VAL == 1){
			int16_t s = (int16_t)(AMPLITUDE * sinf(phase));

			Xil_Out32(I2S_DATA_TX_L_REG, (u32)s);
			Xil_Out32(I2S_DATA_TX_R_REG, (u32)s);

			phase += phase_inc;
			if (phase > 2.0f * 3.14159265f)
				phase -= 2.0f * 3.14159265f;
		}
	}
}

void menu(){
	while(1){
		if (COMM_VAL == AUDIO_COLLISION){
			play_collision_audio();
			COMM_VAL = AUDIO_IDLE;
		} else if (COMM_VAL == AUDIO_WARNING){
			play_warning_audio();
			COMM_VAL = AUDIO_IDLE;
		} else {
			COMM_VAL = AUDIO_IDLE;
		}
	}
}

/* ---------------------------------------------------------------------------- *
 * 									main()										*
 * ---------------------------------------------------------------------------- *
*/
int main(void)
{

//	---------------------------------------------------------------------------------------------
//											DUAL CORE
//	---------------------------------------------------------------------------------------------

	init_platform();

	//Disable cache on OCM
	// S=b1 TEX=b100 AP=b11, Domain=b1111, C=b0, B=b0
	Xil_SetTlbAttributes(0xFFFF0000,0x14de2);
//	while(1){
//		while(COMM_VAL == 0){
//		};
//
//		print("Hello World - ARM1\n\r");
//		sleep(1);
//		COMM_VAL = 0;
//	}
//	---------------------------------------------------------------------------------
//	---------------------------------------------------------------------------------------------

//	xil_printf("Core1 entering main\r\n");
	//Configure the IIC data structure
	IicConfig(XPAR_XIICPS_0_DEVICE_ID);

//	//Configure the Audio Codec's PLL
	AudioPllConfig();

	//Configure the Line in and Line out ports.
	//Call LineInLineOutConfig() for a configuration that
	//enables the HP jack too.
	AudioConfigureJacks();

//	xil_printf("ADAU1761 configured\n\r");
//	audio_poll();
	menu();
	cleanup_platform();
    return 0;
}


