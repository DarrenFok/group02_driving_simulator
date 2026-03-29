/*
 * adventures_with_ip.c
 *
 * Main source file. Contains main() and menu() functions.
 */
#include "adventures_with_ip.h"
#include "xtime_l.h"
#include "xil_mmu.h"

#define sev() __asm__("sev")
#define COMM_VAL (*(volatile unsigned long *)(0xFFFF0000))

#define INTC_DEVICE_ID 		XPAR_PS7_SCUGIC_0_DEVICE_ID
#define BTNS_DEVICE_ID		XPAR_AXI_GPIO_1_DEVICE_ID
#define INTC_GPIO_INTERRUPT_ID XPAR_FABRIC_AXI_GPIO_1_IP2INTC_IRPT_INTR
#define BTN_INT 			XGPIO_IR_CH1_MASK
#define DEBOUNCE_MS 200


XGpio BTNInst;
XScuGic INTCInst;
volatile static int btn_value;

XIicPs Iic;
XGpio Gpio;

int is_recording = 0;
int is_playback = 0;

// INTERRUPTS
void BTN_Intr_Handler(void *InstancePtr)
{
	static int prev = 0;
    static XTime last = 0;


	// Disable GPIO interrupts
	XGpio_InterruptDisable(&BTNInst, BTN_INT);
	// Ignore additional button presses
	if ((XGpio_InterruptGetStatus(&BTNInst) & BTN_INT) != BTN_INT) {
		XGpio_InterruptEnable(&BTNInst, BTN_INT);
		return;
	}
    XTime now;
    XTime_GetTime(&now);

    // COUNTS_PER_SECOND is usually defined in xtime_l.h/BSP
    if ((now - last) < (DEBOUNCE_MS * (COUNTS_PER_SECOND / 1000))) {
        XGpio_InterruptEnable(&BTNInst, BTN_INT);
        return;
    }
    last = now;

	btn_value = XGpio_DiscreteRead(&BTNInst, 1);

	// Center button: toggle recording
	if (btn_value == 0x01) {
		is_recording ^= 1;
		if (is_recording) {
			is_playback = 0;          // don't play while recording
			xil_printf("REC ON\r\n");
		} else {
			xil_printf("REC OFF\r\n");
		}
	}

	// Up button: start playback (or toggle)
	if (btn_value == 0x10) {
		is_playback ^= 1;
		if (is_playback) {
			is_recording = 0;         // don't record while playing
			xil_printf("PLAY ON\r\n");
		} else {
			xil_printf("PLAY OFF\r\n");
		}
	}

    (void)XGpio_InterruptClear(&BTNInst, BTN_INT);
    // Enable GPIO interrupts
    XGpio_InterruptEnable(&BTNInst, BTN_INT);
}

int InterruptSystemSetup(XScuGic *XScuGicInstancePtr)
{
	// Enable interrupt
	XGpio_InterruptEnable(&BTNInst, BTN_INT);
	XGpio_InterruptGlobalEnable(&BTNInst);

	Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
			 	 	 	 	 	 (Xil_ExceptionHandler)XScuGic_InterruptHandler,
			 	 	 	 	 	 XScuGicInstancePtr);
	Xil_ExceptionEnable();


	return XST_SUCCESS;

}

int IntcInitFunction(u16 DeviceId, XGpio *GpioInstancePtr)
{
	XScuGic_Config *IntcConfig;
	int status;

	// Interrupt controller initialisation
	IntcConfig = XScuGic_LookupConfig(DeviceId);
	status = XScuGic_CfgInitialize(&INTCInst, IntcConfig, IntcConfig->CpuBaseAddress);
	if(status != XST_SUCCESS) return XST_FAILURE;

	// Call to interrupt setup
	status = InterruptSystemSetup(&INTCInst);
	if(status != XST_SUCCESS) return XST_FAILURE;

	// Connect GPIO interrupt to handler
	status = XScuGic_Connect(&INTCInst,
					  	  	 INTC_GPIO_INTERRUPT_ID,
					  	  	 (Xil_ExceptionHandler)BTN_Intr_Handler,
					  	  	 (void *)GpioInstancePtr);
	if(status != XST_SUCCESS) return XST_FAILURE;

	// Enable GPIO interrupts interrupt
//	XGpio_InterruptEnable(GpioInstancePtr, 1);
//	XGpio_InterruptGlobalEnable(GpioInstancePtr);

	// Clear any pending interrupt first
	XGpio_InterruptClear(GpioInstancePtr, BTN_INT);

	// Now enable correct channel mask
	XGpio_InterruptEnable(GpioInstancePtr, BTN_INT);
	XGpio_InterruptGlobalEnable(GpioInstancePtr);

	// Enable GPIO and timer interrupts in the controller
	XScuGic_Enable(&INTCInst, INTC_GPIO_INTERRUPT_ID);

	return XST_SUCCESS;
}


/* ---------------------------------------------------------------------------- *
 * 									main()										*
 * ---------------------------------------------------------------------------- *
 * Runs all initial setup functions to initialise the audio codec and IP
 * peripherals, before calling the interactive menu system.
 * ---------------------------------------------------------------------------- */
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
//	---------------------------------------------------------------------------------------------
//	---------------------------------------------------------------------------------------------

	int status;
	xil_printf("Entering Main\r\n");
	//Configure the IIC data structure
	IicConfig(XPAR_XIICPS_0_DEVICE_ID);

	//Configure the Audio Codec's PLL
	AudioPllConfig();

	//Configure the Line in and Line out ports.
	//Call LineInLineOutConfig() for a configuration that
	//enables the HP jack too.
	AudioConfigureJacks();

	xil_printf("ADAU1761 configured\n\r");
//	audio_record()

	/* Initialise GPIO and NCO peripherals */
//	gpio_init();
//	nco_init(&Nco);

	xil_printf("GPIO and NCO peripheral configured\r\n");

	status = XGpio_Initialize(&BTNInst, BTNS_DEVICE_ID);
	if(status != XST_SUCCESS) return XST_FAILURE;
//
//	// Initialize interrupt controller
	status = IntcInitFunction(INTC_DEVICE_ID, &BTNInst);
	if(status != XST_SUCCESS) return XST_FAILURE;

	/* Display interactive menu interface via terminal */
	menu();
	cleanup_platform();
    return 0;
}

/* ---------------------------------------------------------------------------- *
 * 									menu()										*
 * ---------------------------------------------------------------------------- *
 * Presented at system startup. Allows the user to select between three
 * options by pressing certain keys on the keyboard:
 * 		's' - 	Audio loopback streaming
 * 		'n' - 	Tonal noise is generated by an NCO and added to the audio
 * 				being captured from the audio codec.
 * 		'f' - 	The audio + tonal noise is passed to an adaptive LMS noise
 * 				cancellation filter which will use the tonal noise estimate
 * 				to remove the noise from the audio.
 *
 * 	This menu is shown upon exiting from any of the above options.
 * ---------------------------------------------------------------------------- */
void menu(){
	u8 inp = 0x00;
	u32 CntrlRegister;

	/* Turn off all LEDs */
//	Xil_Out32(LED_BASE, 0);

	CntrlRegister = XUartPs_ReadReg(UART_BASEADDR, XUARTPS_CR_OFFSET);

	XUartPs_WriteReg(UART_BASEADDR, XUARTPS_CR_OFFSET,
				  ((CntrlRegister & ~XUARTPS_CR_EN_DIS_MASK) |
				   XUARTPS_CR_TX_EN | XUARTPS_CR_RX_EN));

	xil_printf("\r\n\r\n");
	xil_printf("'s' to start system\r\n");
	xil_printf("----------------------------------------\r\n");

	// Wait for input from UART via the terminal
	while (!XUartPs_IsReceiveData(UART_BASEADDR));
				inp = XUartPs_ReadReg(UART_BASEADDR, XUARTPS_FIFO_OFFSET);
	// Select function based on UART input
	switch(inp){
	case 'r':
		xil_printf("RECORDING AUDIO\r\n");
		xil_printf("Press 'q' to return to the main menu\r\n");
//		audio_record();
		break;
	case 'p':
		xil_printf("PLAYBACK AUDIO\r\n");
		xil_printf("Press 'q' to return to the main menu\r\n");
//		audio_playback();
		break;
	case 's':
//		xil_printf("STREAMING AUDIO\r\n");
//		xil_printf("Press 'q' to return to the main menu\r\n");
//		audio_stream();
		xil_printf("Audio loop running. Press center button to start and stop record. Press up button to playback recording.\r\n");
		audio_loop();
		menu();
		break;
	case 'n':
		xil_printf("ENTERING NOISE GENERATION OPERATION\r\n");
		xil_printf("Select step size via the DIP switches...\r\n\n");
		xil_printf("Press 'q' to return to the main menu\r\n");
//		tonal_noise();
		break;
	case 'f':
		xil_printf("ENTERING LMS FILTERING OPERATION\r\n");
		xil_printf("Press 'q' to return to the main menu\r\n");
//		lms_filter();
		break;
	default:
		menu();
		break;
	} // switch
} // menu()


