/**
 * interrupt.h: Header file for functions containing timer and GPIO interrupt logic
 * Written by Darren Fok
 * February 8th, 2026
 */
#ifndef INTERRUPT_H
#define INTERRUPT_H

extern volatile bool TIMER_INTR_FLG;

// Setup all interrupts of system
int interrupts_init(
		u16 ScuGicDeviceId,
		xTmrCtr *TimerInstancePtr,
		XGpio *GpioPtr,
		u16 TimerIntrId,
		u16 GpioIntrId
);

#endif
