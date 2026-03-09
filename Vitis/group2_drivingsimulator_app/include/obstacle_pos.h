/**
 * obstacle_pos.h: Header for module that contains helper functions related to generating obstacle positions
 * 					from the custom obstacle_pos hardware block
 * Written by: Darren Fok
 * February 4th, 2026
 */

#include <stdint.h>
#include <stdbool.h>

#ifndef OBSTACLE_POS_H
#define OBSTACLE_POS_H

typedef struct {
	uint16_t x, y, w, h;
} ObstaclePosition;

uint32_t hw_lfsr_read(void); // read generated LFSR seed value
void hw_obstacle_set_seed(uint8_t seed); // send seed value from LFSR as input to position hardware block
ObstaclePosition hw_obstacle_read(void); // read output values from obstacle position hardware block

#endif
