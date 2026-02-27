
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

#include "xil_printf.h"

//XScuGic InterruptController; /* Instance of the Interrupt Controller */
//static XScuGic_Config *GicConfig;/* The configuration parameters of thecontroller */
int NUM_BYTES_BUFFER = 5242880;

XGpio Gpio;
XGpio Gpio_1; // GPIO block containing LEDs
XGpio GpioBuf; // GPIO block for buffer swap

int main()
{
	XTmrCtr TimerInstancePtr;

	input_init();
	game_init();
	//-----------Setup Timer Interrupt---------------------------------------


	XTmrCtr_Initialize(&TimerInstancePtr,XPAR_AXI_TIMER_0_DEVICE_ID);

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
	XGpio_Initialize(&Gpio_1, XPAR_AXI_GPIO_1_DEVICE_ID);
	XGpio_Initialize(&GpioBuf, XPAR_AXI_GPIO_2_DEVICE_ID);
//	int isDual = Gpio.IsDual;

	XGpio_SetDataDirection(&Gpio, GPIO_BTN_CH, 0xFFFFFFFF);
	XGpio_SetDataDirection(&Gpio, GPIO_SW_CH, 0xFFFFFFFF);
	XGpio_SetDataDirection(&Gpio, GPIO_1_LED_CH, 0x00000000);

	XGpio_DiscreteWrite(&Gpio_1, GPIO_1_LED_CH, 0x00);
	XGpio_InterruptDisable(&Gpio, XGPIO_IR_MASK);
	XGpio_InterruptClear(&Gpio, XGPIO_IR_MASK);
	XGpio_InterruptEnable(&Gpio, XGPIO_IR_CH1_MASK | XGPIO_IR_CH2_MASK);
	XGpio_InterruptGlobalEnable(&Gpio);

	Interrupt_Init(XPAR_PS7_SCUGIC_0_DEVICE_ID,&TimerInstancePtr, &Gpio);

	uint32_t* frame = (uint32_t*)0x00900000;

	game_step(frame, 0);
	Xil_DCacheFlushRange((UINTPTR)frame, (W * H * sizeof(uint32_t)));

	while(1) {
		XTmrCtr_Start(&TimerInstancePtr,0);
		while(!TIMER_INTR_FLG){}
		TIMER_INTR_FLG = false;

		input_poll_ps_buttons();
		uint32_t event = input_consume_events();

		bool drew = game_step(frame, event);
		if(drew){
			Xil_DCacheFlushRange((UINTPTR)frame, (W * H * sizeof(uint32_t)));
		}


	}
}

