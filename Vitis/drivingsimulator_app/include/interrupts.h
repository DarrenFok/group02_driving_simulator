/**
 * interrupt.h: Header file for functions containing timer and GPIO interrupt logic
 * Written by Darren Fok
 * February 8th, 2026
 */
#ifndef INTERRUPT_H
#define INTERRUPT_H

#include <stdbool.h>
#include "xil_types.h"
#include "xtmrctr.h"
#include "xgpio.h"
#include "xscugic.h"

extern volatile bool TIMER_INTR_FLG;

// Setup all interrupts of system
int Interrupt_Init(
		u16 ScuGicDeviceId,
		XTmrCtr *TimerInstancePtr,
		XGpio *GpioPtr
);

#endif
