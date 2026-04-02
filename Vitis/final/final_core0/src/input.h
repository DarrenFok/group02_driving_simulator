/**
 * Header file for functions and enum related to input
 * Written by Darren Fok
 * Written on February 8th, 2025
 */

#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include <stdbool.h>

enum EventBits : uint32_t{
	// Directional inputs
	EV_LEFT = (1u << 0),
	EV_RIGHT = (1u << 1),
	EV_UP = (1u << 2),
	EV_DOWN = (1u << 3),

	// Confirm button
	EV_CONFIRM = (1u << 4),

	// reset + pause
	EV_RESET = (1u << 5),
	EV_PAUSE = (1u << 6)
};

typedef enum{
	STEER_STRAIGHT = 0,
	STEER_LEFT,
	STEER_RIGHT
} SteerDir;

// checks whether blinkers are armed
bool input_left_blinker_armed();
bool input_right_blinker_armed();

void input_init(); // Initializes input state, debounce counters, and internal flags

void input_tick(); // Updates debounce timers each tick

void input_poll_ps_buttons(); // Poll PB1/PB2 buttons once per tick

uint32_t input_consume_events(); // main loop will read event and clear

// called by GPIO ISR
void input_on_buttons(uint32_t buttons); // Processes button input, detects rising edges, and generates corresponding events with debounce

void input_on_switches(uint32_t sw); // Processes switch input to arm/disarm blinkers and manage cancellation state

SteerDir input_get_steer_dir(void); // Returns current steering direction based on held left/right inputs

// cancels blinkers until switch until it is toggled on/off again
void input_cancel_left_blinker(void);
void input_cancel_right_blinker(void);

// returns whether buttons are held down
bool input_left_hold();
bool input_right_hold();
bool input_up_hold();
bool input_down_hold();

#endif
