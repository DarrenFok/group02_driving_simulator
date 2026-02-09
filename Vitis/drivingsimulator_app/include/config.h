///**
// * config.h: File containing constants
// * Written by Darren Fok
// * February 8th, 2026
// */
//
#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

// Screen size
static const int W = 1280;
static const int H = 1024;

// Button masks
static const uint32_t BTN_LEFT_MASK = 0x04; // btn3
static const uint32_t BTN_RIGHT_MASK = 0x08; // btn4
static const uint32_t BTN_UP_MASK = 0x10; // btn5
static const uint32_t BTN_DOWN_MASK = 0x02; // btn2
static const uint32_t BTN_CENTRE_MASK = 0x01; // btn1

static const uint32_t BTN_RESET_MASK = 0x100; // btn8
static const uint32_t BTN_PAUSE_MASK = 0x200; // btn9

// Debounce constants
static const uint32_t DEBOUNCE_DEFAULT = 10;


// Number of bars (from milestone 0)
static const int NUM_BARS = 5;

// framebuffer base address
static const uintptr_t FRAMEBUFFER_ADDR = 0x00900000;

// GPIO channel
static const int GPIO_CH = 1;

#endif
