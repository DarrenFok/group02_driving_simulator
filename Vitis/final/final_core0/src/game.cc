/**
 * game.cpp: Game state machine (menu, still gameplay, pause)
 * Written by Darren Fok
 * Feb 2026
 */

#include <assets/sprite_car.h>
#include "game.h"

#include "config.h"
#include "input.h"
#include "video.h"
#include "xgpio.h"
#include "xil_printf.h"

#define sev() __asm__("sev")
#define COMM_VAL (*(volatile unsigned long *)(0xFFFF0000))

// Driving states
int drive_car_x = 0;    // left/right position of pixels
int drive_forward = 0;  // drive car forward

// milestone 4
int drive_speed = 0;         // current speed
int drive_odometer = 0;      // accumulated distance
bool drive_gas_on = false;
bool drive_brake_on = false;

// blinker states
static BlinkerState g_blinker_state = BLINKER_OFF; // off by default
static bool g_blink_visible = false;
static int g_blink_counter = 0;

static const int BLINK_HALF_PERIOD_TICKS = 3;

static GameState g_state = STATE_MAIN_MENU;

// menu selection: 0 = start, 1 = quit
static int g_main_menu_sel = 0;

// pause menu: 0 = continue, 1 = quit to main menu
static int g_pause_menu_sel = 0;

// if user quits at menu, show black screen and halt program
static bool g_quit_requested = false;

// if going from game still to pause, to avoid re-rendering game still, then pause
static bool g_game_to_pause = false;

extern XGpio Gpio_1;

static bool g_menu_dirty = true;
static bool g_still_dirty_border = true;
static bool g_still_dirty_game_still = true;
static bool g_still_dirty_hud = true;
static bool g_pause_dirty = true;
static bool g_collision_dirty = true;

//static SteerDir g_last_steer = STEER_STRAIGHT;

// steering position: negative = left, positive = right
static int g_steer_pos = 0;

// tune these
static const int STEER_MAX = 36;          // clamp
static const int STEER_STEP = 3;          // per tick while held
static const int STEER_RETURN_STEP = 2;   // per tick toward 0 when straight
static const int CANCEL_OPPOSITE_THRESH = 18; // how "far" opposite needed

static int g_signal_move_count = 0;
static const int SIGNAL_CANCEL_PRESSES = 3;
static int g_blink_start_x = 0;
static bool g_blink_tracking = false;
static int g_blink_start_side = 0; // -1: divider left of car, +1 right of car, 0 overlapping with car

// lane violation warning state
static bool g_lane_violation_active = false;
static bool g_lane_crossing = false;
static int g_lane_cross_start_side = 0; // side before crossing starts
static int g_prev_lane_side = 0;        // previous divider_side_of_car() result

// obstacle spawning
static ObstaclePosition g_ob_hw;
static bool g_ob_valid = false;
static int g_forward_step_count = 0;
static const int OB_FORWARD_SPAWN_RATE = 8; // every 5 forward steps, new obstacle drawn

static uint8_t g_ob_progress = 0; // 0 is far, grows as obstacle gets closer
static uint8_t g_ob_lane = 0; // right lane = 1 , left  = 0
static ObstacleSprite g_ob_type = OBS_CAR;

static XGpio GpioTextCtrl;
static bool g_text_gpio_ready = false;

/**
 * ===============
 * Blinker Helpers
 * ===============
 */

//static void blinker_set(BlinkerState s){
//	if(g_blinker_state == s) return;
//
//	g_blinker_state = s;
//
//	// reset blinking phase when changing states
//	g_blink_counter = 0;
//	g_blink_visible = (s != BLINKER_OFF);
//
////	// debug print (to remove later)
////	switch(s){
////	case BLINKER_OFF: xil_printf("blinker OFF\r\n"); break;
////	case BLINKER_LEFT: xil_printf("blinker left ARMED \r\n"); break;
////	case BLINKER_RIGHT: xil_printf("blinker right ARMED \r\n"); break;
////
////	}
//}

/**
 * ==========
 * Helper functions for driving
 * ==========
 */

// computes the middle of the right lane, we want the user to start here
static int right_lane_start() {

	const int UI_TOP_H = 90;
    const int UI_BOT_H = 90;
    const int MARGIN_X = 70;

    const int px0 = MARGIN_X;
    const int px1 = W - MARGIN_X - 1;

    const int play_w = px1 - px0 + 1;

    const int halfW_near = (int)(play_w * 0.48f);

    // Right lane center is + half a lane width from road center.
    // For a 2-lane road, lane width near bottom ~= halfW_near,
    // so lane center offset ~= halfW_near / 2.
    return -halfW_near / 2;
}

// when we reset the game, go back to the starting position
static void reset_to_right_lane() {
    drive_car_x = right_lane_start(); // start in right lane
    drive_forward = 0;
    g_steer_pos = 0;
}

/**
 * Determines which side of the car the divider is on
 */
static int divider_side_of_car(int lane_divider_x){
    const int car_screen_x = W / 2;
    const int CAR_HALF_W = 30;
    const int CLEAR_MARGIN = 80; // determines threshold for when car is still crossing or not

    if(lane_divider_x < (car_screen_x - CAR_HALF_W - CLEAR_MARGIN)){
        return -1; // divider fully left of the car
    }
    if(lane_divider_x > (car_screen_x + CAR_HALF_W + CLEAR_MARGIN)){
        return +1; // divider fully right of the car
    }
    return 0; // divider overlaps the car region
}

/**
 * Update whether lane violation is currently occurring
 */
static void update_lane_violation_state(){
    int lane_divider_x = get_lane_divider_x_near_car();
    int current_side = divider_side_of_car(lane_divider_x);

    // crossing start = was in a lane, now overlapping divider
    if(!g_lane_crossing && g_prev_lane_side != 0 && current_side == 0){
        g_lane_crossing = true;
        g_lane_cross_start_side = g_prev_lane_side;

        bool legal = false;

        // started in right lane, moving left, needs left blinker
        if(g_lane_cross_start_side == -1){
            legal = input_left_blinker_armed();
        }
        // started in left lane, moving right, needs right blinker
        else if(g_lane_cross_start_side == +1){
            legal = input_right_blinker_armed();
        }

        g_lane_violation_active = !legal;
        if (g_lane_violation_active) {
			play_warning();
		}
		g_still_dirty_hud = true;
    }
    // if car fully enters other lane, then crossing is complete, disarm
    else if(g_lane_crossing && current_side != 0 && current_side != g_lane_cross_start_side){
        g_lane_crossing = false;
        g_lane_cross_start_side = 0;
        g_lane_violation_active = false;
        stop_audio();
        g_still_dirty_hud = true;
    }
    // if returned back to original lane, then crossing cancelled, disarm
    else if(g_lane_crossing && current_side == g_lane_cross_start_side){
        g_lane_crossing = false;
        g_lane_cross_start_side = 0;
        g_lane_violation_active = false;
        stop_audio();
        g_still_dirty_hud = true;
    }

    g_prev_lane_side = current_side;
}

/**
 * Turn on blinker LEDs depending on blinker state
 */
static void blinker_apply_leds(){
	uint32_t led = 0;

	if(g_blinker_state == BLINKER_LEFT && g_blink_visible){
		led |= (1u << 7); // LED7 on
	}

	if(g_blinker_state == BLINKER_RIGHT && g_blink_visible){
		led |= (1u << 0);
	}

	XGpio_DiscreteWrite(&Gpio_1, GPIO_1_LED_CH, led);
}

static bool blinker_tick(){
	bool changed = false;

	// read armed state from input layer
	const bool left_on = input_left_blinker_armed();
	const bool right_on = input_right_blinker_armed();

	// decide which blinker is on, for now, left will win out if both are on
	BlinkerState desired = BLINKER_OFF;
	if(left_on){
		desired = BLINKER_LEFT;
	}
	else if(right_on){
		desired = BLINKER_RIGHT;
	}

	// if user changes blinker state
	if(desired != g_blinker_state){
		// reset blinking variables
		g_blinker_state = desired;
		g_blink_counter = 0;
		g_blink_visible = (desired != BLINKER_OFF); // initial visibility
		// if blinker is on
		if(desired != BLINKER_OFF){
			g_blink_start_x = drive_car_x; // remember where lane change started
			g_blink_tracking = true; // track lane change

			// record which side of lane divider user is on
			int lane_divider_x = get_lane_divider_x_near_car();
			g_blink_start_side = divider_side_of_car(lane_divider_x);
		}
		// if blinker is off
		else{
			g_blink_tracking = false;
			g_blink_start_side = 0;
		}
		changed = true;
	}

	// if not armed, then make invisible
	if(g_blinker_state == BLINKER_OFF){
		if(g_blink_visible) changed = true;
		g_blink_visible = false;
		g_blink_tracking = false;
		blinker_apply_leds();
		return changed;
	}

	// if armed, then toggle phase every half period
	g_blink_counter++;
	if(g_blink_counter >= BLINK_HALF_PERIOD_TICKS){
		g_blink_counter = 0;
		g_blink_visible = !g_blink_visible;
		changed = true;
	}

	blinker_apply_leds();
	return changed;
}

// Text render helpers

/**
 * Initialize the AXI GPIO peripheral used to send control bits to the text rendering hardware
 */
static void text_ctrl_init(){
    int status = XGpio_Initialize(&GpioTextCtrl, TEXT_CTRL_GPIO_DEVICE_ID);
    if(status == XST_SUCCESS){
        XGpio_SetDataDirection(&GpioTextCtrl, TEXT_CTRL_GPIO_CHANNEL, 0x00000000); // all outputs
        g_text_gpio_ready = true;
    }
    else{
        g_text_gpio_ready = false;
    }
}

/**
 * Build bit field representing the game state, and writes to the FPGA
 */
static void text_ctrl_write(bool state_main_menu,
                            bool state_pause,
                            uint8_t menu_sel,
                            bool lane_violation_active,
							bool state_collision){
    if(!g_text_gpio_ready) return;

    uint32_t v = 0;
    v |= (state_main_menu ? 1u : 0u) << 0; // are we in main menu?
    v |= (state_pause ? 1u : 0u) << 1; // are we paused?
    v |= ((uint32_t)(menu_sel & 0x3)) << 2; // which menu selection is made
    v |= (lane_violation_active ? 1u : 0u) << 4; // is the lane violation demo signal being emitted
    v |= (state_collision ? 1u : 0u) << 5;

    XGpio_DiscreteWrite(&GpioTextCtrl, TEXT_CTRL_GPIO_CHANNEL, v);
}

/**
 * Determines the game state and updates the FPGA with the current control signals
 */
static void text_ctrl_sync(){
    bool state_main_menu = (g_state == STATE_MAIN_MENU);
    bool state_pause = (g_state == STATE_PAUSED);
    bool state_collision = (g_state == STATE_COLLISION);

    uint8_t sel = 0;
    if(g_state == STATE_MAIN_MENU){
        sel = (uint8_t)g_main_menu_sel;
    }
    else if(g_state == STATE_PAUSED){
        sel = (uint8_t)g_pause_menu_sel;
    }

//    bool lane_violation_demo = input_lane_violation_demo();

    text_ctrl_write(state_main_menu, state_pause, sel, g_lane_violation_active, state_collision);
}

/**
 * Resets obstacle state on a hardware level
 */
static void reset_obstacle_state(){
    g_ob_valid = false;
    g_ob_progress = 0;
    g_forward_step_count = 0;
    g_ob_lane = 0;
    g_ob_hw = {0, 0, 0, 0};

    // force software rectangle mode and clear the stored rectangle
    hw_obstacle_set_mode(1);
    hw_obstacle_set_rect(g_ob_hw);
}

/**
 * ========================
 * Private Render functions
 * ========================
 */

static void render_main_menu(uint32_t* frame, int sel){
	// render background
	fill_screen(frame, COL_BLACK);

	// Big panel area (center)
	const int panel_w = 700;
	const int panel_h = 500;
	const int px = (W - panel_w) / 2;
	const int py = (H - panel_h) / 2;

	draw_rect(frame, px, py, panel_w, panel_h, RGB(20, 20, 20));
	draw_border(frame, px, py, panel_w, panel_h, 4, RGB(120, 120, 120));

	// Two option boxes
	const int box_w = 520;
	const int box_h = 140;
	const int bx = px + (panel_w - box_w) / 2;
	const int by0 = py + 110;
	const int by1 = by0 + 190;

	// Start box
	draw_rect(frame, bx, by0, box_w, box_h, RGB(0, 120, 0));
	// Quit box
	draw_rect(frame, bx, by1, box_w, box_h, RGB(140, 0, 0));

	// Highlight selection
	if(sel == 0){
		draw_border(frame, bx - 10, by0 - 10, box_w + 20, box_h + 20, 8, RGB(255, 255, 255));
	}
	else {
		draw_border(frame, bx - 10, by1 - 10, box_w + 20, box_h + 20, 8, RGB(255, 255, 255));
	}
}

static void render_pause_overlay(uint32_t* frame, int sel){
    if(g_game_to_pause){
    	// Darken what's already on screen
    	darken_frame(frame);
    }

    // Overlay panel
    const int pw = 720;
    const int ph = 520;
    const int px = (W - pw) / 2;
    const int py = (H - ph) / 2;

    draw_rect(frame, px, py, pw, ph, RGB(30, 30, 30));
    draw_border(frame, px, py, pw, ph, 6, RGB(220, 220, 220));

    // Two option boxes: Continue / Quit to Menu
    const int box_w = 520;
    const int box_h = 140;
    const int bx = px + (pw - box_w) / 2;
    const int by0 = py + 120;
    const int by1 = by0 + 200;

    // Continue
    draw_rect(frame, bx, by0, box_w, box_h, RGB(0, 120, 0));
    // Quit to Menu
    draw_rect(frame, bx, by1, box_w, box_h, RGB(140, 0, 0));

    if(sel == 0){
    	draw_border(frame, bx - 10, by0 - 10, box_w + 20, box_h + 20, 8, RGB(255, 255, 255));
    }
    else {
    	draw_border(frame, bx - 10, by1 - 10, box_w + 20, box_h + 20, 8, RGB(255, 255, 255));
    }
}

/**
 * Render collision menu
 */
static void render_collision_menu(uint32_t* frame){
	darken_frame(frame);

	const int panel_w = 350;
	const int panel_h = 320;
	const int px = (W - panel_w) / 2;
	const int py = (H - panel_h) / 2;

	// main panel
	draw_rect(frame, px, py, panel_w, panel_h, RGB(30, 30, 30));
	draw_border(frame, px, py, panel_w, panel_h, 6, RGB(220, 220, 220));

	// one OK button
	const int box_w = 220;
	const int box_h = 100;
	const int bx = px + (panel_w - box_w) / 2;
	const int by = py + 180;

	draw_rect(frame, bx, by, box_w, box_h, RGB(140, 0, 0));
	draw_border(frame, bx - 8, by - 8, box_w + 16, box_h + 16, 6, RGB(255,255,255));
}

/**
 * Computes new coordinates/size of obstacle to pass to renderer for a new frame step (when up is pressed)
 * Based upon Elaine's changes to render_game_still to change perspective
 */
static ObstaclePosition compute_obstacle_rect(uint8_t progress, uint8_t lane, int car_x){
	ObstaclePosition o;

	const int UI_TOP_H = 90;
	const int UI_BOT_H = 90;
	const int MARGIN_X = 70;

	const int px0 = MARGIN_X;
	const int px1 = W - MARGIN_X - 1;
	const int py0 = UI_TOP_H;
	const int py1 = H - UI_BOT_H - 1;

	const int play_w = px1 - px0 + 1;
	const int play_h = py1 - py0 + 1;

	const int sky_h = play_h / 6;
	const int y_horizon = py0 + sky_h;

	const int midX = (px0 + px1) / 2;

	const int halfW_far  = (int)(play_w * 0.18f);
	const int halfW_near = (int)(play_w * 0.48f);

	float t = (float)progress / 255.0f;

	if(t < 0.0f) t = 0.0f;
	if(t > 1.0f) t = 1.0f;

	// obstacle moves downward as it gets closer
	int y = y_horizon + (int)(t * (py1 - y_horizon));

	// road width at this depth
	int halfW = (int)(halfW_far * (1.0f - t) + halfW_near * t);

	// same side-to-side perspective style as video.cpp
	const float steer_min = 0.05f;
	float steer = steer_min + (1.0f - steer_min) * t;
	int cx = midX + (int)(car_x * steer);

	// obstacle size grows with depth
	const int w_far = 16;
	const int w_near = 80;
	const int h_far = 16;
	const int h_near = 80;

	int w = (int)(w_far * (1.0f - t) + w_near * t);
	int h = (int)(h_far * (1.0f - t) + h_near * t);

	// 2-lane road only
	int lane_offset = (lane == 0) ? -(halfW / 2) : (halfW / 2);

	int center_x = cx + lane_offset;

	o.x = (uint16_t)(center_x - w / 2);
	o.y = (uint16_t)y;
	o.w = (uint16_t)w;
	o.h = (uint16_t)h;

	return o;
}

/**
 * Gets the hit box of the car for collision checking
 */
static void get_car_hitbox(int &x0, int &y0, int &x1, int &y1){
    const int CAR_HITBOX_W = 240;
    const int CAR_HITBOX_H = 70;
    const int CAR_HITBOX_CENTER_X = W / 2;
    const int CAR_HITBOX_CENTER_Y = 900;

    x0 = CAR_HITBOX_CENTER_X - CAR_HITBOX_W / 2;
    y0 = CAR_HITBOX_CENTER_Y - CAR_HITBOX_H / 2;
    x1 = x0 + CAR_HITBOX_W - 1;
    y1 = y0 + CAR_HITBOX_H - 1;
}

/**
 * Render car hit box
 */
static void render_car_hitbox(uint32_t* frame){
    int x0, y0, x1, y1;
    const int scale = 10;
    get_car_hitbox(x0, y0, x1, y1);

    // draw test sprite here (testing)
    // center the sprite inside the hitbox
    int spr_w = CAR_W * scale;
	int spr_h = CAR_H * scale;

	int spr_x = x0 + ((x1 - x0 + 1) - spr_w) / 2;

	// base position: slightly above bottom of hitbox
	int base_y = y1 - spr_h - 20;

	// small bounce on car tied to motion
	int bounce = 0;
	if(drive_speed > 0){
		bounce = (drive_forward / 10) % 3;   // 0,1,2 repeating
	}

	int spr_y = base_y + bounce;

	draw_sprite(frame, spr_x, spr_y, car_sprite, CAR_W, CAR_H, scale);

    draw_border(frame, x0, y0, x1 - x0 + 1, y1 - y0 + 1, 3, RGB(255, 255, 0));
}

/**
 * Check whether obstacle collides with car
 */
static bool obstacle_hits_car(const ObstaclePosition& o){
    int car_x0, car_y0, car_x1, car_y1;
    get_car_hitbox(car_x0, car_y0, car_x1, car_y1);

    int ob_x0 = o.x;
    int ob_y0 = o.y;
    int ob_x1 = o.x + o.w - 1;
    int ob_y1 = o.y + o.h - 1;

    bool overlap_x = !(ob_x1 < car_x0 || ob_x0 > car_x1);
    bool overlap_y = !(ob_y1 < car_y0 || ob_y0 > car_y1);

    return overlap_x && overlap_y;
}

void play_collision(){
	COMM_VAL = 1;
}

void play_warning(){
	COMM_VAL = 2;
}

void stop_audio(){
	COMM_VAL = 0;
}

/**
 * ==========
 * Public API
 * ==========
 */

void game_init(){
	g_state = STATE_MAIN_MENU;
	g_main_menu_sel = 0;
	g_pause_menu_sel = 0;
	g_quit_requested = false;
	g_menu_dirty = true;
	g_collision_dirty = true;

	drive_car_x = right_lane_start();  // left lane start
	drive_forward = 0;
	g_steer_pos = 0;

	g_blinker_state = BLINKER_OFF;
	g_blink_visible = false;
	g_blink_counter = 0;
	g_blink_start_x = 0;
	g_blink_tracking = false;
	g_blink_start_side = 0;

	// lane violation variables
	g_lane_violation_active = false;
	g_lane_crossing = false;
	g_lane_cross_start_side = 0;
	g_prev_lane_side = divider_side_of_car(get_lane_divider_x_near_car());

	xil_printf("User starting position = %d\r\n", drive_car_x);

	// obstacles init
	reset_obstacle_state();

	// text rendering init
	text_ctrl_init();
	text_ctrl_sync();
}

// getters
GameState get_game_state(){
	return g_state;
}

// getters for obstacles
bool is_obstacle_valid() {
    return g_ob_valid;
}

ObstaclePosition get_obstacle_rect() {
    return g_ob_hw;
}

ObstacleSprite get_obstacle_type() {
    return g_ob_type;
}

bool game_step(uint32_t* frame, uint32_t events){
	bool drew = false;
	// if PB1 (reset button) is pushed, then go to main menu
	if(events & EV_RESET){
		g_state = STATE_MAIN_MENU;
		g_main_menu_sel = 0;
		g_pause_menu_sel = 0;
		g_quit_requested = false;
		g_menu_dirty = true;
		g_pause_dirty = true;
		g_collision_dirty = true;

		g_blinker_state = BLINKER_OFF;
		g_blink_visible = false;
		g_blink_counter = 0;
		g_blink_tracking = false;
		g_blink_start_side = 0;
		blinker_apply_leds();

		// lane violation variables
		g_lane_violation_active = false;
		g_lane_crossing = false;
		g_lane_cross_start_side = 0;
		g_prev_lane_side = divider_side_of_car(get_lane_divider_x_near_car());

		reset_to_right_lane();
		render_main_menu(frame, g_main_menu_sel);
		drew = true;
		text_ctrl_sync();
		return drew;
	}

	if(g_quit_requested){
		fill_screen(frame, RGB(0, 0, 0)); // make screen black
		text_ctrl_sync();
		return true;
	}

	const bool up = (events & EV_UP) != 0;
	const bool down = (events & EV_DOWN) != 0;
	const bool left = (events & EV_LEFT) != 0;
	const bool right = (events & EV_RIGHT) != 0;

	const bool up_hold = input_up_hold();
	const bool down_hold = input_down_hold();
//	const bool left_hold = input_left_hold();
//	const bool right_hold = input_right_hold();

	const bool confirm = (events & EV_CONFIRM) != 0;
	const bool pause = (events & EV_PAUSE) != 0;


	if(g_state == STATE_GAME_STILL){
		SteerDir sd = input_get_steer_dir();

		if(sd == STEER_LEFT){
			g_steer_pos -= STEER_STEP;
		}
		else if(sd == STEER_RIGHT){
			g_steer_pos += STEER_STEP;
		}
		else {
			// return toward center when no steering held
			if(g_steer_pos > 0) g_steer_pos -= STEER_RETURN_STEP;
			else if(g_steer_pos < 0) g_steer_pos += STEER_RETURN_STEP;
		}

		// clamp
		if(g_steer_pos > STEER_MAX) g_steer_pos = STEER_MAX;
		if(g_steer_pos < -STEER_MAX) g_steer_pos = -STEER_MAX;

		if(input_left_blinker_armed() && g_steer_pos >= CANCEL_OPPOSITE_THRESH){
			input_cancel_left_blinker();   // latch cancels until switch off then on
			g_blink_tracking = false;
			g_blink_start_side = 0;
			g_still_dirty_hud = true;
		}
		if(input_right_blinker_armed() && g_steer_pos <= -CANCEL_OPPOSITE_THRESH){
			input_cancel_right_blinker();
			g_blink_tracking = false;
			g_blink_start_side = 0;
			g_still_dirty_hud = true;
		}
	}

	switch(g_state){
	case STATE_MAIN_MENU: {
		bool changed = false;

		if(up || down){
			g_main_menu_sel = 1 - g_main_menu_sel; // toggle between 0 and 1
			changed = true;
		}

		if(confirm){
			if(g_main_menu_sel == 0){
				g_state = STATE_GAME_STILL;

				// reset variables to reset game to default state
				reset_to_right_lane();
				// initialize driving position
				drive_car_x = right_lane_start();
				drive_forward = 0;
				reset_obstacle_state();

				// reset lane violation variables
				g_lane_violation_active = false;
				g_lane_crossing = false;
				g_lane_cross_start_side = 0;
				g_prev_lane_side = divider_side_of_car(get_lane_divider_x_near_car());

				g_still_dirty_border = true;
				g_still_dirty_game_still = true;
				g_still_dirty_hud = true;
//				render_game_still(frame);
				text_ctrl_sync();
				return false;
			}
			else{ // quit
				g_quit_requested = true;
				fill_screen(frame, COL_BLACK);
				text_ctrl_sync();
				return true;
			}
		}

		if(changed || g_menu_dirty){
			render_main_menu(frame, g_main_menu_sel);
			g_menu_dirty = false;
			drew = true;
		}
	}break;

	case STATE_GAME_STILL: {
		if(up_hold){
			g_forward_step_count++; // increase step count
			xil_printf("up step=%d\r\n", g_forward_step_count);

			if(!g_ob_valid && g_forward_step_count >= OB_FORWARD_SPAWN_RATE){ // if 8 steps reached
				g_forward_step_count = 0; // reset count

				// get random seed from LFSR
				uint32_t r = hw_lfsr_read();
				xil_printf("SPAWN! lfsr=0x%08lx\r\n", (unsigned long)r);

//				// set spawn mode
//				hw_obstacle_set_mode(0);
//
//				// feed into obstacle_pos module
//				hw_obstacle_set_seed((uint8_t)(r & 0xFF));
//
//				// read new obstacle from HW
//				g_ob_hw = hw_obstacle_read();
				g_ob_valid = true;

				xil_printf("OB x=%d y=%d w=%d h=%d\r\n", g_ob_hw.x, g_ob_hw.y, g_ob_hw.w, g_ob_hw.h);

				g_ob_progress = 0;
				g_ob_lane = (uint8_t)(r & 0x1);
				g_ob_type = (ObstacleSprite)((r >> 1) % OB_SPRITE_MAX); //spawn sprite

				// immediately hand off to software-controlled rectangle
				g_ob_hw = compute_obstacle_rect(g_ob_progress, g_ob_lane, drive_car_x);
				hw_obstacle_set_mode(1);
				hw_obstacle_set_rect(g_ob_hw);

				// re-draw so that it appears
				g_still_dirty_game_still = true;
			}
		}

		// put this logic outside up_hold so that obstacles accelerate/decelerate with speed
		if(g_ob_valid && drive_speed > 0){

			int ob_step = 2 + drive_speed / 8;
			if (ob_step > 30) ob_step = 30;

			if(g_ob_progress < 240){
				g_ob_progress += ob_step; // tune later if needed
				if(g_ob_progress > 255) g_ob_progress = 255;
			}

			else{
				// compute final near-frame obstacle rectangle
				g_ob_hw = compute_obstacle_rect(255, g_ob_lane, drive_car_x);

				if(obstacle_hits_car(g_ob_hw)){
					xil_printf("COLLISION!\r\n");

					// trigger collision audio
					play_collision();

					g_state = STATE_COLLISION;

					// for now, just invalidate obstacle and stop here
					// later this will switch to crash menu
					g_ob_valid = false;
					g_ob_progress = 0;

					g_collision_dirty = true;

					text_ctrl_sync();
					return true;
				}
				else{
					g_ob_valid = false;
					g_ob_progress = 0;
					xil_printf("obstacle expired\r\n");
				}
			}

			if(g_ob_valid){
				g_ob_hw = compute_obstacle_rect(g_ob_progress, g_ob_lane, drive_car_x);

				// set mode to write position with software
				hw_obstacle_set_mode(1);

				// pass obstacle object with coordinates and details to hardware renderer
				hw_obstacle_set_rect(g_ob_hw);

				g_still_dirty_game_still = true;
			}
		}


		// ***** This part is elaine's milestone 3 + 4
		// *****

//		if(right_hold && !left_hold){ // steer right
//			drive_car_x -= 8;
//			g_still_dirty_game_still = true;
//
//		}
//		if(left_hold && !right_hold){ // steer left
//			drive_car_x += 8;
//			g_still_dirty_game_still = true;
//		}

		if(g_steer_pos != 0){
			drive_car_x -= g_steer_pos / 3;
			g_still_dirty_game_still = true;
		}

		// clamp so it doesn't go insane
		if(drive_car_x < -250) drive_car_x = -250;
		if(drive_car_x >  250) drive_car_x =  250;

		update_lane_violation_state();

		if(g_ob_valid){
			g_ob_hw = compute_obstacle_rect(g_ob_progress, g_ob_lane, drive_car_x);

			// set mode to write position with software
			hw_obstacle_set_mode(1);

			hw_obstacle_set_rect(g_ob_hw);
			g_still_dirty_game_still = true;
		}

		int lane_divider_x = get_lane_divider_x_near_car();

//		// cancel blinker once car has crossed the lane divider
//		if(g_blink_tracking){
//		    int current_side = divider_side_of_car(lane_divider_x);
//
//		    if(g_blinker_state == BLINKER_LEFT){
//		        // divider must pass the car's RIGHT edge
//		        if(g_blink_start_side <= 0 && current_side == +1){
//		            input_cancel_left_blinker();
//		            g_blink_tracking = false;
//		            g_blink_start_side = 0;
//		            g_still_dirty_hud = true;
//		        }
//		    }
//		    else if(g_blinker_state == BLINKER_RIGHT){
//		        // divider must pass the car's LEFT edge
//		        if(g_blink_start_side >= 0 && current_side == -1){
//		            input_cancel_right_blinker();
//		            g_blink_tracking = false;
//		            g_blink_start_side = 0;
//		            g_still_dirty_hud = true;
//		        }
//		    }
//		}

		drive_gas_on = up_hold;
		drive_brake_on = down_hold;

		// vehicle physics
		if (drive_gas_on && !drive_brake_on) {
			drive_speed += 2;
		}
		else if (drive_brake_on && !drive_gas_on) {
			drive_speed -= 4;
		}
		else {
			drive_speed -= 1; // slowdown
		}

		// clamp speed
		if (drive_speed < 0) drive_speed = 0;
		if (drive_speed > 180) drive_speed = 180;

		// accumulate motion / odometer
		drive_forward += drive_speed;
		drive_odometer += drive_speed;

		// if any of these changed, redraw HUD + road
		g_still_dirty_game_still = true;
		g_still_dirty_hud = true;

		// *****
		// 		end of elaine's milestone 3 + 4
		// *****

		if(blinker_tick()){
			g_still_dirty_hud = true;
		}

		if(events & ~(EV_PAUSE)){
			g_still_dirty_game_still = true;
		}

		if(g_still_dirty_border){
			render_game_border(frame);
			g_still_dirty_border = false;
			g_still_dirty_game_still = true;
			g_still_dirty_hud = true;
			drew = true;
		}

		// re-draw whats needed
		if(g_still_dirty_game_still){
			render_game_still(frame);
			render_car_hitbox(frame);
			g_still_dirty_game_still = false;
			drew = true;
		}

		if(g_still_dirty_hud){
			bool left_vis  = (g_blinker_state == BLINKER_LEFT)  && g_blink_visible;
			bool right_vis = (g_blinker_state == BLINKER_RIGHT) && g_blink_visible;
			render_game_hud(frame);
			render_game_blinker_arrows(frame, left_vis, right_vis);
			g_still_dirty_hud = false;
			drew = true;
		}

		// if pause button, then bring up pause menu
		if(pause){
			g_state = STATE_PAUSED;
			g_pause_menu_sel = 0;
			g_game_to_pause = true;
//			render_pause_overlay(frame, g_pause_menu_sel);
//			g_game_to_pause = false;
//			drew = true;
			g_pause_dirty = true;
			text_ctrl_sync();
			return false;
		}
	}break;

	case STATE_PAUSED: {
		bool changed = false;

//		if(g_game_to_pause){ // only re-render game still if going from game still to pause
//			render_game_still(frame);
//		}

		if(up || down){
			g_pause_menu_sel = 1 - g_pause_menu_sel;
			changed = true;
		}

		if(pause){ // if pause, then treat as toggle and go back to game still
			g_state = STATE_GAME_STILL;
			g_still_dirty_border = true;
			g_still_dirty_game_still = true;
			g_still_dirty_hud = true;
			text_ctrl_sync();
			return false;
		}

		if(confirm){
			if(g_pause_menu_sel == 0){ // continue
				g_state = STATE_GAME_STILL;
				g_still_dirty_border = true;
				g_still_dirty_game_still = true;
				g_still_dirty_hud = true;
				render_game_still(frame);
				text_ctrl_sync();
				return true;
			}

			else{ // quit, go back to main menu
				g_state = STATE_MAIN_MENU;
				g_main_menu_sel = 0;
				g_menu_dirty = true;
				render_main_menu(frame, g_main_menu_sel);
				text_ctrl_sync();
				return true;
			}
		}

		if(changed || g_pause_dirty){
			render_pause_overlay(frame, g_pause_menu_sel);
			g_game_to_pause = false;
			g_pause_dirty = false;
			drew = true;
		}

	}break;

	case STATE_COLLISION: {
		if(g_collision_dirty){
			render_collision_menu(frame);
			g_collision_dirty = false;
			drew = true;
		}

		if(confirm){
			// reset game state once user 'quits' after collision
			g_state = STATE_MAIN_MENU;
			g_main_menu_sel = 0;
			g_menu_dirty = true;
			g_collision_dirty = true;

			// reset obstacle state
			reset_obstacle_state();
			reset_to_right_lane();

		    g_lane_violation_active = false;
		    g_lane_crossing = false;
		    g_lane_cross_start_side = 0;
		    g_prev_lane_side = divider_side_of_car(get_lane_divider_x_near_car());

			render_main_menu(frame, g_main_menu_sel);
			text_ctrl_sync();
			return true;
		}
	}break;

	default: // safety fallback
		g_state = STATE_MAIN_MENU;
		g_main_menu_sel = 0;
		render_main_menu(frame, g_main_menu_sel);
		text_ctrl_sync();
		break;
	}
	text_ctrl_sync();
	return drew;
}
