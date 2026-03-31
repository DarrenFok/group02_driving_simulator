/*
 * adventures_with_ip.c
 *
 * Main source file. Contains main() and menu() functions.
 */
#include "adventures_with_ip.h"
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
#define AUDIO_PLAY 1
#define AUDIO_ACK 2
#define AUDIO_READY 3

#define BTNS_DEVICE_ID		XPAR_AXI_GPIO_1_DEVICE_ID

XIicPs Iic;
XGpio Gpio;

int is_playback = 0;
extern const int16_t audio_stored[];
extern const uint32_t audio_stored_len;

// just play stored audio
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
		if (COMM_VAL == 1){
			audio_poll();
			COMM_VAL = 0;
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


