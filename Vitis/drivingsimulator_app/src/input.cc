/**
 * input.cc: Implementation for functions and enum related to input
 * Written by Darren Fok
 * Written on February 8th, 2025
 */

#include "input.h"
#include "config.h"

static volatile uint32_t events = 0;
static volatile uint32_t prev_button_state;
static volatile uint32_t debounce_ticks;

void input_init(){
	events = 0;
	prev_button_state = 0;
	debounce_ticks = 0;
}

void input_tick(){
	if(debounce_ticks > 0){
		debounce_ticks--;
	}
}

uint32_t input_consume_events(){
	uint32_t e = events;
	events = 0; // clear event for next store
	return e;
}

void input_on_buttons(uint32_t buttons){
	if(debounce_ticks != 0){ // passthrough old value
		prev_button_state = buttons;
		return;
	}

	uint32_t rising = buttons & (~prev_buttons);

	if(rising & BTN_LEFT_MASK){
		events |= EV_LEFT;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_RIGHT_MASK){
		events |= EV_RIGHT;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_UP_MASK){
		events |= EV_UP;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_DOWN_MASK){
		events |= EV_DOWN;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_CENTRE_MASK){
		events |= EV_CONFIRM;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_RESET_MASK){
		events |= EV_RESET;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_PAUSE_MASK){
		events |= EV_PAUSE;
		debounce_ticks = DEBOUNCE_DEFAULT;
	}

	prev_button_state = buttons;

}
