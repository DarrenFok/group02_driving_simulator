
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


volatile bool TIMER_INTR_FLG;
XScuGic InterruptController; /* Instance of the Interrupt Controller */
static XScuGic_Config *GicConfig;/* The configuration parameters of thecontroller */
int NUM_BYTES_BUFFER = 5242880;

// set constants for screen size
static const int W = 1280;
static const int H = 1024;

// interrupt IDs
#define TIMER_INTR_ID XPAR_FABRIC_AXI_TIMER_0_INTERRUPT_INTR
#define GPIO_INTR_ID XPAR_FABRIC_AXI_GPIO_0_IP2INTC_IRPT_INTR

// XGpio globals
XGpio Gpio;
static const int GPIO_CH = 1;
static volatile uint32_t events = 0; // shared between main and interrupt handler to store events happened
static volatile uint32_t prev_button_state = 0; // check previous button state for edge detection

/*
 * Takes red, green and blue values and converts it into a RGB color code
 * Desired format: 0x00RRGGBB
 * Source: https://www.w3schools.com/html/html_colors_hex.asp
 *
 * int r: Red value
 * int g: Green value
 * int b: Blue value
 *
 * return: RGB color code
 */
static inline uint32_t RGB(uint8_t r, uint8_t g, uint8_t b){
	return ((uint32_t)r << 16 | (uint32_t)g << 8 | (uint32_t)b);
}

static const uint32_t palette[5] = {
		RGB(255, 0, 0), // red
		RGB(255, 255, 0), // yellow
		RGB(0, 255, 0), // green
		RGB(0, 0, 255), // blue
		RGB(255, 0, 255) // magenta
};

/*
 * Function to draw the vertical color lines
 *
 * uint32_t* frame: Points to the first pixel of the frame buffer
 * int color_shift: How many positions to shift each color (depending on left or right button press)
 * uint32_t* The array of RGB values of each color being displayed
 * int num_bars: The number of bars (for the demo, it'll be 5)
 */
void render_vertical_lines(uint32_t* frame, int color_shift, const uint32_t* palette, int num_bars){

	int bar_width = W / num_bars; // width of bar in pixels
	if(bar_width <= 0){  // error handling in case a negative value is given for the bar_width, set to default of 1 pixel
		bar_width = 1;
	}

	// bounding shift within [0, num_bars-1]
	color_shift = color_shift % num_bars;
	if(color_shift < 0){
		color_shift += num_bars;
	}

	// loop through every pixel
	for(int y = 0; y < H; y++){ // vertical pixel loop
		uint32_t* row = frame + y * W;

		for(int x = 0; x < W; x++){ // horizontal pixel loop
			int bar_idx = x / bar_width; //calculate which bar index

			if(bar_idx >= num_bars){ // bound bar index
				bar_idx = num_bars - 1;
			}

			int color_idx = (bar_idx - color_shift) % num_bars; // calculate the new color of the bar
																// modulo to ensure wrap and not go above num_bars
			if(color_idx < 0){ // modulo can result in negative, ensure that it wraps properly
				color_idx += num_bars;
			}

			// render
			row[x] = palette[color_idx];

		}
	}
}



void Timer_InterruptHandler(XTmrCtr *data, u8 TmrCtrNumber)
{
	XTmrCtr_Stop(data,TmrCtrNumber);
	XTmrCtr_Reset(data,TmrCtrNumber);
	//Update Stuff
	TIMER_INTR_FLG = true;
}

/**
 * GPIO interrupt handler for buttons
 */
void GPIO_Button_InterruptHandler(void *CallbackRef){
	XGpio *GpioPtr = (XGpio*)CallbackRef;

	uint32_t status = XGpio_InterruptGetStatus(GpioPtr);

	// check if CH1 caused interrupt, if not then ignore
	if(status & XGPIO_IR_CH1_MASK){
		uint32_t buttons = XGpio_DiscreteRead(GpioPtr, GPIO_CH); // read current button state

		uint32_t rising = buttons & (~prev_button_state); // check which bits changed from 0 to 1, determine which button was pressed
		prev_button_state = buttons; // set new previous state

		if(rising & 0x04){ // if left
			events |= (1u << 0); // store information in 1st bit
		}
		if(rising & 0x08){ // if right
			events |= (1u << 1); // store information in 2nd bit
		}
	}

	XGpio_InterruptClear(GpioPtr, status); // clear interrupt to prep for next interrupt fire
}

int SetUpInterruptSystem(XScuGic *XScuGicInstancePtr){
	Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
	(Xil_ExceptionHandler) XScuGic_InterruptHandler,
	XScuGicInstancePtr);
	Xil_ExceptionEnable();
	return XST_SUCCESS;
}

/*Setup all interrupts of the system*/
int ScuGicInterrupt_Init(u16 DeviceId,XTmrCtr *TimerInstancePtr, XGpio *GpioPtr)
{
	int Status;
	GicConfig = XScuGic_LookupConfig(DeviceId);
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

	return XST_SUCCESS;
}

int main()
{
	XTmrCtr TimerInstancePtr;
	int xStatus;
	//-----------Setup Timer Interrupt---------------------------------------

	xStatus = XTmrCtr_Initialize(&TimerInstancePtr,XPAR_AXI_TIMER_0_DEVICE_ID);

	XTmrCtr_SetHandler(&TimerInstancePtr,
	(XTmrCtr_Handler)Timer_InterruptHandler,
	&TimerInstancePtr);

	//Reset Values
	XTmrCtr_SetResetValue(&TimerInstancePtr,
	0, //Change with generic value
	//0xFFF0BDC0);
	//0x23C34600);
	//0xDC3CB9FF
	0xFFE035FB);
	//Interrupt Mode and Auto reload
	XTmrCtr_SetOptions(&TimerInstancePtr,
	XPAR_AXI_TIMER_0_DEVICE_ID,
	(XTC_INT_MODE_OPTION | XTC_AUTO_RELOAD_OPTION ));

	// GPIO initialization
	xStatus = XGpio_Initialize(&Gpio, XPAR_AXI_GPIO_0_DEVICE_ID);
	XGpio_SetDataDirection(&Gpio, GPIO_CH, 0xFFFFFFFF);

	XGpio_InterruptClear(&Gpio, XGPIO_IR_CH1_MASK);
	XGpio_InterruptEnable(&Gpio, XGPIO_IR_CH1_MASK);
	XGpio_InterruptGlobalEnable(&Gpio);

	xStatus=ScuGicInterrupt_Init(XPAR_PS7_SCUGIC_0_DEVICE_ID,&TimerInstancePtr, &Gpio);


	// move inside the interrupt init
//	/*Enable the interrupt for the device and then cause (simulate) an interrupt so the handlers will be called*/
//	XScuGic_Enable(&InterruptController, 61);
//	XScuGic_SetPriorityTriggerType(&InterruptController, 61, 0xa0, 3);


//	int loop = 0;
//	int * image_buffer_pointer = (int *)0x00900000;
//	int * image1_pointer = (int *)0x018D2008;
//	int * image2_pointer = (int *)0x020BB00C;
//	int * image3_pointer = (int *)0x028A4010;
//	int * image4_pointer = (int *)0x0308D014;
//	int * image5_pointer = (int *)0x03876018;


	uint32_t* frame = (uint32_t*)0x00900000;

	// state variables
	int color_shift = 0; // which way colors will be rotated
//	bool last_btnl = false; // previous state of btnl
//	bool last_btnr = false; // previous state of btnr

	// initial draw
	render_vertical_lines(frame, color_shift , palette, 5);
	Xil_DCacheFlushRange((UINTPTR)frame, W*H*sizeof(uint32_t)); // flush cache to prevent artifacts

	while(1) {
		XTmrCtr_Start(&TimerInstancePtr,0);
		while(TIMER_INTR_FLG == false){
		}

		TIMER_INTR_FLG = false;

//		if(loop == 0){
//			memcpy(image_buffer_pointer, image1_pointer, NUM_BYTES_BUFFER);
//		}
//		else if(loop==1){
//			memcpy(image_buffer_pointer, image2_pointer, NUM_BYTES_BUFFER);
//		}
//		else if(loop==2){
//			memcpy(image_buffer_pointer, image3_pointer, NUM_BYTES_BUFFER);
//		}
//		else if(loop==3){
//			memcpy(image_buffer_pointer, image4_pointer, NUM_BYTES_BUFFER);
//		}
//		else if(loop==4){
//			memcpy(image_buffer_pointer, image5_pointer, NUM_BYTES_BUFFER);
//		}
//		loop++;
//		loop = loop % 5;

		// read buttons
//		uint32_t buttons = XGpio_DiscreteRead(&Gpio, GPIO_CH);
//		printf("buttons=0x%08lx\r\n", (unsigned long)button);

		// assign signal based on button pressed or not
//		bool btnl = (buttons & 0x04) != 0;
//		bool btnr = (buttons & 0x08) != 0;
//		bool changed = false; // checks if any shifts were made, prevent unnecessary rendering

//		if(btnl && !last_btnl){  // if left button press, and last state was not "pressed"
//			color_shift = (color_shift - 1) % 5; // shift left
//			changed = true;
//		}
//
//		if(btnr && !last_btnr){ // if right button, and last state was not "pressed"
//			color_shift = (color_shift + 1) % 5;
//			changed = true;
//		}
//
//		// store state of button
//		last_btnl = btnl;
//		last_btnr = btnr;
//
//		if(changed){ // only render if any changes are to be made
//			render_vertical_lines(frame, color_shift, palette, 5);
//			Xil_DCacheFlushRange((UINTPTR)frame, W*H*sizeof(uint32_t)); // flush cache to prevent artifacts
//		}

		uint32_t event = events;
		if(event){
			events = 0;
			if(event & (1u << 0)){
				color_shift = (color_shift - 1) % 5; // shift left
			}
			if(event & (1u << 1)){
				color_shift = (color_shift + 1) % 5;
			}
			render_vertical_lines(frame, color_shift, palette, 5);
			Xil_DCacheFlushRange((UINTPTR)frame, W*H*sizeof(uint32_t));

		}
	}
}

