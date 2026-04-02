/**
 * interupts.cc: Implementations for functions containing timer and GPIO interrupt logic
 * Functions taken from VGA controller tutorial, modified for our usage
 * Written by Darren Fok
 * Feburary 8th, 2026
 */

#include "interrupts.h"

#include "xil_exception.h"
#include "xparameters.h"

#include "config.h" // contains constants
#include "input.h"
#include "xstatus.h"

volatile bool TIMER_INTR_FLG = false;

static XScuGic InterruptController;
static XScuGic_Config *GicConfig;

// Handles timer interrupts by resetting the timer, updating debounce timing, and setting the frame tick flag
static void Timer_InterruptHandler(XTmrCtr *data, u8 TmrCtrNumber){
	XTmrCtr_Stop(data,TmrCtrNumber);
	XTmrCtr_Reset(data,TmrCtrNumber);

	// insert input_tick() function
	input_tick();

	//Update Stuff
	TIMER_INTR_FLG = true;
}

// Handles GPIO interrupts by reading button and switch inputs, forwarding them to the input module, and clearing the interrupt
void GPIO_Button_InterruptHandler(void *CallbackRef){
	XGpio *GpioPtr = (XGpio*)CallbackRef;

	uint32_t status = XGpio_InterruptGetStatus(GpioPtr);

	// check if CH1 (buttons) caused interrupt, if not then ignore
	if(status & XGPIO_IR_CH1_MASK){
		uint32_t buttons = XGpio_DiscreteRead(GpioPtr, GPIO_BTN_CH); // read current button state

		// input_on_buttons function
		input_on_buttons(buttons);
	}

	// check if CH2 (switches) caused interrupt, if not then ignore
		if(status & XGPIO_IR_CH2_MASK){
			uint32_t sw = XGpio_DiscreteRead(GpioPtr, GPIO_SW_CH);
			input_on_switches(sw);
	}

	XGpio_InterruptClear(GpioPtr, status); // clear interrupt to prep for next interrupt fire
}

// Initializes the exception system and registers the interrupt controller with the CPU exception handler
int SetUpInterruptSystem(XScuGic *XScuGicInstancePtr){

    Xil_ExceptionInit();  // <-- add this

	Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
	(Xil_ExceptionHandler) XScuGic_InterruptHandler,
	XScuGicInstancePtr);
	Xil_ExceptionEnable();
	return XST_SUCCESS;
}

// Initializes and connects timer and GPIO interrupts, configures priorities, and enables interrupt sources
int Interrupt_Init(
		u16 ScuGicDeviceId,
		XTmrCtr *TimerInstancePtr,
		XGpio *GpioPtr
){
	int Status;

	GicConfig = XScuGic_LookupConfig(ScuGicDeviceId);
	if (NULL == GicConfig) {
		return XST_FAILURE;
	}

	Status = XScuGic_CfgInitialize(&InterruptController, GicConfig,
	GicConfig->CpuBaseAddress);
	if (Status != XST_SUCCESS) {
		return XST_FAILURE;
	}

	Status = SetUpInterruptSystem(&InterruptController);
	if (Status != XST_SUCCESS) {
		return XST_FAILURE;
	}

	/*Connect a device driver handler that will be called when an interrupt for the device occurs, the device driver handler performs the specific interrupt processing for the device*/
	Status = XScuGic_Connect(&InterruptController,
			TIMER_INTR_ID,
			(Xil_ExceptionHandler)XTmrCtr_InterruptHandler,
			(void *)TimerInstancePtr);

	if (Status != XST_SUCCESS) {
		return XST_FAILURE;
	}

	XTmrCtr_SetHandler(TimerInstancePtr,
	(XTmrCtr_Handler)Timer_InterruptHandler,
	TimerInstancePtr);

	XScuGic_InterruptMaptoCpu(&InterruptController, 0x02, TIMER_INTR_ID);
	XScuGic_InterruptMaptoCpu(&InterruptController, 0x02, GPIO_INTR_ID);

	// enable timer interrupt
	XScuGic_Enable(&InterruptController, TIMER_INTR_ID);
	// set timer interrupt's priority, is same as gpio
	XScuGic_SetPriorityTriggerType(&InterruptController, TIMER_INTR_ID, 0xA0, 3);

	// gpio interrupt
	Status = XScuGic_Connect(&InterruptController,
			GPIO_INTR_ID,
			(Xil_ExceptionHandler)GPIO_Button_InterruptHandler,
			(void*)GpioPtr);
	if(Status != XST_SUCCESS){
		return XST_FAILURE;
	}

	// enable gpio interrupt
	XScuGic_Enable(&InterruptController, GPIO_INTR_ID);
	// set gpio interrupt priority
	XScuGic_SetPriorityTriggerType(&InterruptController, GPIO_INTR_ID, 0xA0, 3);

	// enable AXI GPIO interrupts for both channels
	// disable both, then clear any pending
	XGpio_InterruptDisable(GpioPtr, XGPIO_IR_MASK);
	XGpio_InterruptClear(GpioPtr, XGPIO_IR_MASK);

	// enable both channels
	XGpio_InterruptEnable(GpioPtr, XGPIO_IR_CH1_MASK | XGPIO_IR_CH2_MASK);

	// global enable
	XGpio_InterruptGlobalEnable(GpioPtr);

	return XST_SUCCESS;
}
