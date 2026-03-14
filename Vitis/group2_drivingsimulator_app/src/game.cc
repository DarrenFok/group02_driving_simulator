/**
 * game.cpp: Game state machine (menu, still gameplay, pause)
 * Written by Darren Fok
 * Feb 2026
 */

#include "game.h"
#include "input.h"
#include "video.h"
#include "config.h"
//#include "text.h"

#include "xgpio.h"
#include <xil_printf.h>

// blinker states
static BlinkerState g_blinker_state = BLINKER_OFF; // off by default
static bool g_blink_visible = false;
static int g_blink_counter = 0;

static const int BLINK_HALF_PERIOD_TICKS = 3;

static GameState g_state = STATE_MAIN_MENU;

static int g_main_menu_sel = 0; // menu selection: 0 = start, 1 = quit
static int g_pause_menu_sel = 0; // pause menu: 0 = continue, 1 = quit to main menu
static bool g_quit_requested = false; // if user quits at menu, show black screen and halt program
static bool g_game_to_pause = false; // if going from game still to pause, to avoid re-rendering game still, then pause

extern XGpio Gpio_1;

// variables determining whether still needs to be re-rendered
static bool g_menu_dirty = true;
static bool g_still_dirty_border = true;
static bool g_still_dirty_game_still = true;
static bool g_still_dirty_hud = true;
static bool g_pause_dirty = true;

static int g_steer_pos = 0; // steering position: negative = left, positive = right

// TODO: tune these
static const int STEER_MAX = 30;          // clamp
static const int STEER_STEP = 2;          // per tick while held
static const int STEER_RETURN_STEP = 1;   // per tick toward 0 when straight
static const int CANCEL_OPPOSITE_THRESH = 18; // how "far" opposite needed

// obstacle spawning
static ObstaclePosition g_ob_hw;
static bool g_ob_valid = false;
static int g_forward_step_count = 0;
static const int OB_FORWARD_SPAWN_RATE = 5; // every 5 forward steps, new obstacle drawn

//// lane violation demo
//static bool g_lane_violation = false;
//static bool g_warning_bright_phase = false;
//static int  g_warning_flash_counter = 0;
//
//static const int WARNING_FLASH_HALF_PERIOD_TICKS = 3;

/**
 *  Lane violation demo helper
 */

//static bool warning_flash_tick(bool violation_on){
//    bool changed = false;
//
//    if(!violation_on){
//        if(g_warning_bright_phase != false || g_warning_flash_counter != 0){
//            changed = true;
//        }
//        g_warning_bright_phase = false;
//        g_warning_flash_counter = 0;
//        return changed;
//    }
//
//    g_warning_flash_counter++;
//    if(g_warning_flash_counter >= WARNING_FLASH_HALF_PERIOD_TICKS){
//        g_warning_flash_counter = 0;
//        g_warning_bright_phase = !g_warning_bright_phase;
//        changed = true;
//    }
//
//    return changed;
//}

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

	if(desired != g_blinker_state){
		g_blinker_state = desired;
		g_blink_counter = 0;
		g_blink_visible = (desired != BLINKER_OFF);
		changed = true;
	}

	// if not armed, then make invisible
	if(g_blinker_state == BLINKER_OFF){
		if(g_blink_visible) changed = true;
		g_blink_visible = false;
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

//	// title text
//	const int title_x = px + (panel_w - 272) / 2;
//	const int title_y = py + 30;
//	draw_text_message(frame, W, H, title_x, title_y, RGB(255,255,255), TEXT_DRIVING_SIMULATOR, 2);
//
//	// start text
//	const int start_x = bx + (box_w - 120) / 2;
//	const int start_y = by0 + (box_h - 24) / 2;
//	draw_text_message(frame, W, H, start_x, start_y, RGB(255,255,255), TEXT_START, 3);
//
//	// quit text
//	const int quit_x = bx + (box_w - 96) / 2;
//	const int quit_y = by1 + (box_h - 24) / 2;
//	draw_text_message(frame, W, H, quit_x, quit_y, RGB(255,255,255), TEXT_QUIT, 3);


}

static void render_pause_overlay(uint32_t* frame, int sel){
    if(g_game_to_pause){
    	// Darken what’s already on screen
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
    draw_rect(frame, bx, by0, box_w, box_h, RGB(0, 90, 140));
    // Quit to Menu
    draw_rect(frame, bx, by1, box_w, box_h, RGB(160, 80, 0));

    if(sel == 0){
    	draw_border(frame, bx - 10, by0 - 10, box_w + 20, box_h + 20, 8, RGB(255, 255, 255));
    }
    else {
    	draw_border(frame, bx - 10, by1 - 10, box_w + 20, box_h + 20, 8, RGB(255, 255, 255));
    }

//    // pause text
//    const int pause_x = px + (pw - 120) / 2;
//    const int pause_y = py + 40;
//    draw_text_message(frame, W, H, pause_x, pause_y, RGB(255,255,255), TEXT_PAUSE, 3);
//
//    // resume text
//    const int resume_x = bx + (box_w - 144) / 2;
//    const int resume_y = by0 + (box_h - 24) / 2;
//    draw_text_message(frame, W, H, resume_x, resume_y, RGB(255,255,255), TEXT_RESUME, 3);
//
//    // quit text
//    const int quit_x = bx + (box_w - 96) / 2;
//    const int quit_y = by1 + (box_h - 24) / 2;
//    draw_text_message(frame, W, H, quit_x, quit_y, RGB(255,255,255), TEXT_QUIT, 3);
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

	// obstacles
	g_ob_valid = false;
	g_forward_step_count = 0;

//	// lane violation demo
//	g_lane_violation = false;
//	g_warning_bright_phase = false;
//	g_warning_flash_counter = 0;
}

GameState get_game_state(){
	return g_state;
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
		render_main_menu(frame, g_main_menu_sel);
		drew = true;
		return drew;
	}

	if(g_quit_requested){
		fill_screen(frame, RGB(0, 0, 0)); // make screen black
		return true;
	}

	const bool up = (events & EV_UP) != 0;
	const bool down = (events & EV_DOWN) != 0;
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
		}
		if(input_right_blinker_armed() && g_steer_pos <= -CANCEL_OPPOSITE_THRESH){
			input_cancel_right_blinker();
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
				g_still_dirty_border = true;
				g_still_dirty_game_still = true;
				g_still_dirty_hud = true;
//				render_game_still(frame);
				return false;
			}
			else{ // quit
				g_quit_requested = true;
				fill_screen(frame, COL_BLACK);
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
		if(up){
			g_forward_step_count++; // increase step count
			xil_printf("up step=%d\r\n", g_forward_step_count);

			if(g_forward_step_count >= OB_FORWARD_SPAWN_RATE){ // if 5 steps reached
				g_forward_step_count = 0; // reset count

				// get random seed from LFSR
				uint32_t r = hw_lfsr_read();
				xil_printf("SPAWN! lfsr=0x%08lx\r\n", (unsigned long)r);

				// feed into obstacle_pos module
				hw_obstacle_set_seed((uint8_t)(r & 0xFF));

				// read new obstacle from HW
				g_ob_hw = hw_obstacle_read();
				g_ob_valid = true;

				xil_printf("OB x=%d y=%d w=%d h=%d\r\n",
				                   g_ob_hw.x, g_ob_hw.y, g_ob_hw.w, g_ob_hw.h);

				// re-draw so that it appears
				g_still_dirty_game_still = true;
			}
		}

		if(blinker_tick()){
			g_still_dirty_hud = true;
		}

//		g_lane_violation = input_lane_violation_demo();

//		if(warning_flash_tick(g_lane_violation)){
//		    g_still_dirty_hud = true;
//		}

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

			// old code for software rendering
//			if(g_ob_valid){
//				draw_obstacle(frame, &g_ob_hw, RGB(255, 0, 0));
//			}

			g_still_dirty_game_still = false;
			drew = true;
		}

		if(g_still_dirty_hud){
			bool left_vis  = (g_blinker_state == BLINKER_LEFT)  && g_blink_visible;
			bool right_vis = (g_blinker_state == BLINKER_RIGHT) && g_blink_visible;
			render_game_blinker_arrows(frame, left_vis, right_vis);

//			// lane violation warning
//			// WARNING is 7 chars, scale 3 => width = 7 * 8 * 3 = 168
//			// text height = 8 * 3 = 24
//			const int warn_x = (W - 168) / 2;
//			const int warn_y = (90 - 24) / 2;
//
//			uint32_t warn_color;
//			if(g_lane_violation && g_warning_bright_phase){
//				warn_color = RGB(255, 255, 0);   // bright yellow
//			}
//			else {
//				warn_color = RGB(30, 30, 30);   // faint grey almost black
//			}
//
//			draw_text_message(frame, W, H, warn_x, warn_y, warn_color, TEXT_WARNING, 3);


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
			return false;
		}

		if(confirm){
			if(g_pause_menu_sel == 0){ // continue
				g_state = STATE_GAME_STILL;
				g_still_dirty_border = true;
				g_still_dirty_game_still = true;
				g_still_dirty_hud = true;
				render_game_still(frame);
				return true;
			}

			else{ // quit, go back to main menu
				g_state = STATE_MAIN_MENU;
				g_main_menu_sel = 0;
				g_menu_dirty = true;
				render_main_menu(frame, g_main_menu_sel);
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

	default: // safety fallback
		g_state = STATE_MAIN_MENU;
		g_main_menu_sel = 0;
		render_main_menu(frame, g_main_menu_sel);
		break;
	}
	return drew;
}
