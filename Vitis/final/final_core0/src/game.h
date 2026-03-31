
/**
 * game.h: Game state machine (menu, still gameplay, pause)
 * Written by Darren Fok
 * February 9th,  2026
 */

#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <obstacle_pos.h>

extern int drive_car_x;
extern int drive_forward;

static int g_lane = 1;         // current lane: 0 = left, 1 = center, 2 = right
static int g_target_lane = 1;  // where the car is moving to

enum GameState : uint8_t {
    STATE_MAIN_MENU = 0,
    STATE_GAME_STILL,
    STATE_PAUSED,
	STATE_COLLISION
};

enum BlinkerState : uint8_t {
	BLINKER_OFF = 0,
	BLINKER_LEFT,
	BLINKER_RIGHT
};

static BlinkerState g_blinker = BLINKER_OFF;

// Call once at startup
void game_init();

// Call once per tick/frame when you want to update/render, events comes from input_consume_events()
bool game_step(uint32_t* frame, uint32_t events);

// Optional getter (useful for debugging)
GameState game_get_state();
BlinkerState game_get_blinker_state();
int game_is_left_blink_visible();
int game_is_right_blink_visible();

#endif
