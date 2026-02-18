/**
 * game.cpp: Game state machine (menu, still gameplay, pause)
 * Written by Darren Fok
 * Feb 2026
 */

#include "game.h"
#include "input.h"
#include "video.h"
#include "config.h"

static GameState g_state = STATE_MAIN_MENU;

// menu selection: 0 = start, 1 = quit
static int g_main_menu_sel = 0;

// pause menu: 0 = continue, 1 = quit to main menu
static int g_pause_menu_sel = 0;

// if user quits at menu, show black screen and halt program
static bool g_quit_requested = false;

// if going from game still to pause, to avoid re-rendering game still, then pause
static bool g_game_to_pause = false;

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
}

GameState get_game_state(){
	return g_state;
}

void game_step(uint32_t* frame, uint32_t events){
	// if PB1 (reset button) is pushed, then go to main menu
	if(events & EV_RESET){
		g_state = STATE_MAIN_MENU;
		g_main_menu_sel = 0;
		g_pause_menu_sel = 0;
		g_quit_requested = false;
		render_main_menu(frame, g_main_menu_sel);
		return;
	}

	if(g_quit_requested){
		fill_screen(frame, RGB(0, 0, 0)); // make screen black
		return;
	}

	const bool up = (events & EV_UP) != 0;
	const bool down = (events & EV_DOWN) != 0;
	const bool confirm = (events & EV_CONFIRM) != 0;
	const bool pause = (events & EV_PAUSE) != 0;

	switch(g_state){
	case STATE_MAIN_MENU: {
		if(up || down){
			g_main_menu_sel = 1 - g_main_menu_sel; // toggle between 0 and 1
		}

		if(confirm){
			if(g_main_menu_sel == 0){
				g_state = STATE_GAME_STILL;
				render_game_still(frame);
				return;
			}
			else{ // quit
				g_quit_requested = true;
				fill_screen(frame, COL_BLACK);
				return;
			}
		}

		render_main_menu(frame, g_main_menu_sel);
	}break;

	case STATE_GAME_STILL: {
		// render game still
		render_game_still(frame);

		// if pause button, then bring up pause menu
		if(pause){
			g_state = STATE_PAUSED;
			g_pause_menu_sel = 0;
			g_game_to_pause = true;
			render_pause_overlay(frame, g_pause_menu_sel);
			g_game_to_pause = false;
			return;
		}
	}break;

	case STATE_PAUSED: {
		if(g_game_to_pause){ // only re-render game still if going from game still to pause
			render_game_still(frame);
		}

		if(up || down){
			g_pause_menu_sel = 1 - g_pause_menu_sel;
		}

		if(pause){ // if pause, then treat as toggle and go back to game still
			g_state = STATE_GAME_STILL;
			render_game_still(frame);
			return;
		}

		if(confirm){
			if(g_pause_menu_sel == 0){ // continue
				g_state = STATE_GAME_STILL;
				render_game_still(frame);
				return;
			}

			else{ // quit, go back to main menu
				g_state = STATE_MAIN_MENU;
				g_main_menu_sel = 0;
				render_main_menu(frame, g_main_menu_sel);
				return;
			}
		}
		render_pause_overlay(frame, g_pause_menu_sel);
		g_game_to_pause = false;
	}break;

	default: // safety fallback
		g_state = STATE_MAIN_MENU;
		g_main_menu_sel = 0;
		render_main_menu(frame, g_main_menu_sel);
		break;
	}
}
