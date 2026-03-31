/*
 * ip_functions.c
 *
 * Contains all functions which pertain to setup and use of IP periperals.
 */

#include <stdint.h>
#include "adventures_with_ip.h"
#include "ip_functions.h"
#include "sleep.h"

/* ---------------------------------------------------------------------------- *
 * 								audio_stream()									*
 * ---------------------------------------------------------------------------- *
 * This function performs audio loopback streaming by sampling the input audio
 * from the codec and then immediately passing the sample to the output of the
 * codec.
 *
 * The main menu can be accessed by entering 'q' on the keyboard.
 * ---------------------------------------------------------------------------- */
#define BUFFER_SIZE 480000 //10s
u32 rec_left[BUFFER_SIZE], rec_right[BUFFER_SIZE]; // created buffers for storing audio
int recorded_samples = 0;

//void audio_record(){
//	u32 in_left, in_right;
//	int i = 0;
//
//	while (!XUartPs_IsReceiveData(UART_BASEADDR)){
////	while (is_recording && i < BUFFER_SIZE){
//
//		usleep(21);
//
//		// Read audio input from codec
//		in_left = Xil_In32(I2S_DATA_RX_L_REG);
//		in_right = Xil_In32(I2S_DATA_RX_R_REG);
//
//		Xil_Out32(I2S_DATA_TX_L_REG, in_left);
//		Xil_Out32(I2S_DATA_TX_R_REG, in_right);
//
////		rec_left[i] = in_left;
////		rec_right[i] = in_right;
////		i++;
//
//		if (is_recording && i < BUFFER_SIZE) {
//			// store audio input
//			rec_left[i] = in_left;
//			rec_right[i] = in_right;
//			i++;
//		}
//	}
//
////	============================For debugging purposes===========================================
//	recorded_samples = i;
//	xil_printf("Recorded %d samples\r\n", i);
//
////	for (int ii = 0; ii < 8 && ii < i; ii++) {
////	  xil_printf("L[%d]=0x%08x R[%d]=0x%08x\r\n", ii, rec_left[ii], ii, rec_right[ii]);
////	}
////
////	int mid = i/2;
////	for (int i2 = mid; i2 < mid+8 && i2 < i; i2++) {
////	  xil_printf("L[%d]=0x%08x R[%d]=0x%08x\r\n", i2, rec_left[i2], i2, rec_right[i2]);
////	}
////	============================For debugging purposes===========================================
//
//	/* If input from the terminal is 'q', then return to menu.
//	 * Else, continue streaming. */
//	if(XUartPs_ReadReg(UART_BASEADDR, XUARTPS_FIFO_OFFSET) == 'q') menu();
//	else audio_record();
//} // audio record
//
//void audio_loop(void)
//{
//    u32 in_left, in_right;
//    int rec = 0;
//    int play = 0;
//
//    while (1) {
//
//        if (XUartPs_IsReceiveData(UART_BASEADDR)) {
//            char c = XUartPs_ReadReg(UART_BASEADDR, XUARTPS_FIFO_OFFSET);
//            if (c == 'q') {
//                Xil_Out32(I2S_DATA_TX_L_REG, 0);
//                Xil_Out32(I2S_DATA_TX_R_REG, 0);
//                return;
//            }
//        }
//
//        usleep(21); // loop runs really fast, this is a temp timer to slow it down to match audio sample rate
//
//// -------- PLAYBACK MODE --------
//		if (is_playback && recorded_samples > 0) {
//
//			Xil_Out32(I2S_DATA_TX_L_REG, rec_left[play]);
//			Xil_Out32(I2S_DATA_TX_R_REG, rec_right[play]);
//
//			play++;
//			if (play >= recorded_samples) {
//				play = 0; // this just loops playback
//			}
//
//			continue; // skip passthrough when playing
//		}
//		// -------- PASSTHROUGH + RECORDING --------
//
//		if (is_recording) {
//
//		    in_left  = Xil_In32(I2S_DATA_RX_L_REG);
//		    in_right = Xil_In32(I2S_DATA_RX_R_REG);
//
//		    // passthrough while recording
//		    Xil_Out32(I2S_DATA_TX_L_REG, in_left);
//		    Xil_Out32(I2S_DATA_TX_R_REG, in_right);
//
//		    // store
//		    if (rec < BUFFER_SIZE) {
//		        rec_left[rec]  = in_left;
//		        rec_right[rec] = in_right;
//		        rec++;
//		        recorded_samples = rec;
//		    } else {
//		        is_recording = 0;
//		    }
//
//		} else {
//		    // not recording and not playing -> silence
//		    Xil_Out32(I2S_DATA_TX_L_REG, 0);
//		    Xil_Out32(I2S_DATA_TX_R_REG, 0);
//		}
//    }
//}
//
//void audio_playback(){
//
//	int n = recorded_samples;          // play exactly what i recorded
//	if (n <= 0) {
//		xil_printf("Nothing recorded yet.\r\n");
////		menu();
//		return;
//	}
//
//	xil_printf("Playing back %d samples\r\n", n);
//
//	for (int i = 0; i < n; i++){
//
//        if (!is_playback) break;
//
//		usleep(21);
//
//		Xil_Out32(I2S_DATA_TX_L_REG, rec_left[i]);
//		Xil_Out32(I2S_DATA_TX_R_REG, rec_right[i]);
//
//	}
//	Xil_Out32(I2S_DATA_TX_L_REG, 0);
//	Xil_Out32(I2S_DATA_TX_R_REG, 0);
//	/* If input from the terminal is 'q', then return to menu.
//	 * Else, continue streaming. */
//	if(XUartPs_ReadReg(UART_BASEADDR, XUARTPS_FIFO_OFFSET) == 'q') menu();
//	else audio_playback();
//} // audio playback
//
//void audio_stream(){
//	u32  in_left, in_right;
//	int i = 0;
//
//	while (!XUartPs_IsReceiveData(UART_BASEADDR)){
//
//		usleep(21);
//
//		// Read audio input from codec
//		in_left = Xil_In32(I2S_DATA_RX_L_REG);
//		in_right = Xil_In32(I2S_DATA_RX_R_REG);
////		// Write audio output to codec
//		Xil_Out32(I2S_DATA_TX_L_REG, in_left);
//		Xil_Out32(I2S_DATA_TX_R_REG, in_right);
//
//	}
//
//	recorded_samples = i;
//	xil_printf("Recorded %d samples\r\n", i);
//
//	/* If input from the terminal is 'q', then return to menu.
//	 * Else, continue streaming. */
//	if(XUartPs_ReadReg(UART_BASEADDR, XUARTPS_FIFO_OFFSET) == 'q') menu();
////	else audio_stream();
//} // audio_stream()
//
//
///* ---------------------------------------------------------------------------- *
// * 								gpio_initi()									*
// * ---------------------------------------------------------------------------- *
// * Initialises the GPIO driver for the push buttons and switches.
// * ---------------------------------------------------------------------------- */
//unsigned char gpio_init()
//{
//	int Status;
//
//	Status = XGpio_Initialize(&Gpio, BUTTON_SWITCH_ID);
//	if(Status != XST_SUCCESS) return XST_FAILURE;
//
//	XGpio_SetDataDirection(&Gpio, SWITCH_CHANNEL, 0xFF);
//	XGpio_SetDataDirection(&Gpio, BUTTON_CHANNEL, 0xFF);
//
//	return XST_SUCCESS;
//}
