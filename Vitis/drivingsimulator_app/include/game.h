/**
 * game.h: Game state machine (menu, still gameplay, pause)
 * Written by Darren Fok
 * February 9th,  2026
 */

#ifndef GAME_H
#define GAME_H

#include <stdint.h>

enum GameState : uint8_t {
    STATE_MAIN_MENU = 0,
    STATE_GAME_STILL,
    STATE_PAUSED
};

// Call once at startup
void game_init();

// Call once per tick/frame when you want to update/render, events comes from input_consume_events()
void game_step(uint32_t* frame, uint32_t events);

// Optional getter (useful for debugging)
GameState game_get_state();

#endif
