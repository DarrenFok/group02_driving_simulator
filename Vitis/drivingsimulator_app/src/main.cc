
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


volatile bool TIMER_INTR_FLG;
XScuGic InterruptController; /* Instance of the Interrupt Controller */
static XScuGic_Config *GicConfig;/* The configuration parameters of thecontroller */
int NUM_BYTES_BUFFER = 5242880;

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


int main()
{
	XTmrCtr TimerInstancePtr;
	XGpio Gpio;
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

	// state variables
	int color_shift = 0; // which way colors will be rotated

	// initial draw
	render_vertical_lines(frame, color_shift , palette, 5);
	Xil_DCacheFlushRange((UINTPTR)frame, W*H*sizeof(uint32_t)); // flush cache to prevent artifacts

	uint32_t btns = XGpio_DiscreteRead(&Gpio, 1);
			printf("Buttons raw = 0x%08X\n", btns);

	while(1) {
		XTmrCtr_Start(&TimerInstancePtr,0);
		while(TIMER_INTR_FLG == false){
		}

		TIMER_INTR_FLG = false;

		input_poll_ps_buttons();

		uint32_t event = input_consume_events();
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

