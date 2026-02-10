
//Empty C++ Application
#include <stdio.h>
#include "xil_types.h"
#include "xtmrctr.h"
#include "xparameters.h"

#include "xil_io.h"
#include "xil_exception.h"
#include "xscugic.h"
#include <cstdlib>
#include "xil_cache.h"

// used for fixed width ints
#include <string.h>
#include <stdint.h>
// GPIO library for buttons
#include "xgpio.h"

#include "config.h"
#include "input.h"
#include "interrupts.h"
#include "video.h"
#include "game.h"


volatile bool TIMER_INTR_FLG;
XScuGic InterruptController; /* Instance of the Interrupt Controller */
static XScuGic_Config *GicConfig;/* The configuration parameters of thecontroller */
int NUM_BYTES_BUFFER = 5242880;

int main()
{
	XTmrCtr TimerInstancePtr;
	XGpio Gpio;

	input_init();
	game_init();
	//-----------Setup Timer Interrupt---------------------------------------


	XTmrCtr_Initialize(&TimerInstancePtr,XPAR_AXI_TIMER_0_DEVICE_ID);

	XTmrCtr_SetHandler(&TimerInstancePtr,
	(XTmrCtr_Handler)Timer_InterruptHandler,
	&TimerInstancePtr);

	//Reset Values
	XTmrCtr_SetResetValue(&TimerInstancePtr,
	0, //Change with generic value
	0xFFE035FB); // calculate for 60Hz

	//Interrupt Mode and Auto reload
	XTmrCtr_SetOptions(&TimerInstancePtr,
	XPAR_AXI_TIMER_0_DEVICE_ID,
	(XTC_INT_MODE_OPTION | XTC_AUTO_RELOAD_OPTION ));

	// GPIO initialization
	XGpio_Initialize(&Gpio, XPAR_AXI_GPIO_0_DEVICE_ID);
	XGpio_SetDataDirection(&Gpio, GPIO_CH, 0xFFFFFFFF);

	XGpio_InterruptClear(&Gpio, XGPIO_IR_CH1_MASK);
	XGpio_InterruptEnable(&Gpio, XGPIO_IR_CH1_MASK);
	XGpio_InterruptGlobalEnable(&Gpio);

	Interrupt_Init(XPAR_PS7_SCUGIC_0_DEVICE_ID,&TimerInstancePtr, &Gpio);

	uint32_t* frame = (uint32_t*)0x00900000;

	game_step(frame, 0);
	Xil_DCacheFlushRange((UINTPTR)frame, (UINTPTR)(W * H * sizeof(uint32_t)));

	while(1) {
		XTmrCtr_Start(&TimerInstancePtr,0);
		while(TIMER_INTR_FLG == false){
		}

		TIMER_INTR_FLG = false;

		input_poll_ps_buttons();

		uint32_t event = input_consume_events();

		game_step(frame, ev);

		Xil_DCacheFlushRange((UINTPTR)frame, (UINTPTR)(W * H * sizeof(uint32_t)));
	}
}

