/**
 * input.cc: Implementation for functions and enum related to input
 * Written by Darren Fok
 * Written on February 8th, 2025
 */

#include "input.h"

#include "xgpiops.h"
#include "xstatus.h"
#include "xparameters.h"
#include "config.h"

static volatile uint32_t events = 0;
static volatile uint32_t prev_button_state;
static volatile uint32_t btn_debounce_ticks;
static volatile uint32_t prev_sw_state;
static volatile uint32_t sw_debounce_ticks;
static volatile bool left_armed = false;
static volatile bool right_armed = false;
static volatile bool steer_left_down = false;
static volatile bool steer_right_down = false;
static volatile bool left_cancelled = false;
static volatile bool right_cancelled = false;
static volatile uint32_t curr_btn_state = 0;

// PS state variables
static XGpioPs PsGpio;
static int ps_ok = 0;
static uint32_t prev_pb_state = 0;

// Initializes PS GPIO once for reading push buttons (reset/pause)
static void ps_gpio_init_once(){
	if(ps_ok) return; // if already done, return

	XGpioPs_Config *cfg = XGpioPs_LookupConfig(XPAR_XGPIOPS_0_DEVICE_ID);
	if(!cfg) return; // if config fail, return

	int status = XGpioPs_CfgInitialize(&PsGpio, cfg, cfg->BaseAddr);
	if(status != XST_SUCCESS) return; // if initialize fails, return

	// PB1 = MIO50, PB2 = MIO51 (inputs)
	XGpioPs_SetDirectionPin(&PsGpio, PB1_MIO_PIN, 0);
	XGpioPs_SetDirectionPin(&PsGpio, PB2_MIO_PIN, 0);
	XGpioPs_SetOutputEnablePin(&PsGpio, PB1_MIO_PIN, 0);
	XGpioPs_SetOutputEnablePin(&PsGpio, PB2_MIO_PIN, 0);

	// Prime previous state so we don't trigger fake rising edges at boot
	uint32_t pb1 = (uint32_t)XGpioPs_ReadPin(&PsGpio, PB1_MIO_PIN) & 1u;
	uint32_t pb2 = (uint32_t)XGpioPs_ReadPin(&PsGpio, PB2_MIO_PIN) & 1u;
	prev_pb_state = (pb1 ? 1u : 0u) | (pb2 ? 2u : 0u);

	ps_ok = 1; // lets us know ps init was done
}

// Returns whether the blinkers are currently armed
bool input_left_blinker_armed(){ return left_armed; }
bool input_right_blinker_armed(){ return right_armed;}

// Initializes input state, debounce counters, and internal flags
void input_init(){
	events = 0;
	prev_button_state = 0;
	btn_debounce_ticks = 0;
	prev_sw_state = 0;
	sw_debounce_ticks = 0;
	left_armed = false;
	right_armed = false;
	steer_left_down = false;
	steer_right_down = false;
	left_cancelled = false;
	right_cancelled = false;
	curr_btn_state = 0;
}

// Updates debounce timers each tick
void input_tick(){
	if(btn_debounce_ticks > 0){
		btn_debounce_ticks--;
	}
	if(sw_debounce_ticks > 0){
		sw_debounce_ticks--;
	}
}

// Returns and clears accumulated input events for this frame
uint32_t input_consume_events(){
	uint32_t e = events;
	events = 0; // clear event for next store
	return e;
}

// Processes button input, detects rising edges, and generates corresponding events with debounce
void input_on_buttons(uint32_t buttons){
	curr_btn_state = buttons;

	steer_left_down = (buttons & BTN_LEFT_MASK) != 0;
	steer_right_down = (buttons & BTN_RIGHT_MASK) != 0;

	if(btn_debounce_ticks != 0){ // passthrough old value
		prev_button_state = buttons;
		return;
	}

	uint32_t rising = buttons & (~prev_button_state);

	if(rising & BTN_LEFT_MASK){
		events |= EV_LEFT;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_RIGHT_MASK){
		events |= EV_RIGHT;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_UP_MASK){
		events |= EV_UP;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_DOWN_MASK){
		events |= EV_DOWN;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}

	if(rising & BTN_CENTRE_MASK){
		events |= EV_CONFIRM;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}

	prev_button_state = buttons;

}

// Processes switch input to arm/disarm blinkers and manage cancellation state
void input_on_switches(uint32_t sw){
    bool sw_left_on  = (sw & SW_LEFT_MASK) != 0;
    bool sw_right_on = (sw & SW_RIGHT_MASK) != 0;

    // if user turns the switch OFF, clear the cancelled latch
    if(!sw_left_on)  left_cancelled  = false;
    if(!sw_right_on) right_cancelled = false;

    // armed only if switch is ON and not cancelled
    left_armed  = sw_left_on  && !left_cancelled;
    right_armed = sw_right_on && !right_cancelled;

    prev_sw_state = sw;
}

// Polls PS push buttons (reset/pause) and generates events on rising edges
void input_poll_ps_buttons(){
	ps_gpio_init_once(); // in case it doesnt before
	if(!ps_ok) return;

	uint32_t pb1 = (uint32_t)XGpioPs_ReadPin(&PsGpio, PB1_MIO_PIN) & 1u; // reset
	uint32_t pb2 = (uint32_t)XGpioPs_ReadPin(&PsGpio, PB2_MIO_PIN) & 1u; // pause
	uint32_t now = (pb1 ? 1u : 0u) | (pb2 ? 2u : 0u); // bit 0=PB1, bit 1 = PB2

	// track state but don't generate event
	if(btn_debounce_ticks != 0){
		prev_pb_state = now;

		return;
	}

	uint32_t rising = now & (~prev_pb_state);

	if(rising & 0x1u){
		events |= EV_RESET;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}
	if(rising & 0x2u){
		events |= EV_PAUSE;
		btn_debounce_ticks = DEBOUNCE_DEFAULT;
	}

	prev_pb_state = now;
}

// Returns current steering direction based on held left/right inputs
SteerDir input_get_steer_dir(void){
	if(steer_left_down && !steer_right_down) return STEER_LEFT;
	if(steer_right_down && !steer_left_down) return STEER_RIGHT;
	return STEER_STRAIGHT;
}

// Cancels blinkers until switch is toggled off and on again
void input_cancel_left_blinker(void){
    left_cancelled = true;
    left_armed = false;
}

void input_cancel_right_blinker(void){
    right_cancelled = true;
    right_armed = false;
}

// Returns whether buttons are currently held down
bool input_left_hold(){
	return (curr_btn_state & BTN_LEFT_MASK) != 0;
}

bool input_right_hold(){
	return (curr_btn_state & BTN_RIGHT_MASK) != 0;
}

bool input_up_hold(){
	return (curr_btn_state & BTN_UP_MASK) != 0;
}

bool input_down_hold(){
	return (curr_btn_state & BTN_DOWN_MASK) != 0;
}
