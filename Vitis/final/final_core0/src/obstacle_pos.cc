/**
 * obstacle_pos.h: Implementation for module that contains helper functions related to generating obstacle positions
 * 					from the custom obstacle_pos hardware block
 * Written by: Darren Fok
 * February 4th, 2026
 */

#include "obstacle_pos.h"
#include "xil_io.h"
#include "config.h"
#include <xil_printf.h>

/**
 * Reads a generated output value from the LFSR hardware block
 *
 * return: Seed value from LFSR hardware block
 */
uint32_t hw_lfsr_read(void){
	return Xil_In32(LFSR_BASEADDR);
}

/**
 * Sets mode bit to pass to obstacle_pos to determine whether obstacle position is from IP or software
 */

void hw_obstacle_set_mode(uint8_t mode){
	Xil_Out32(OBST_BASEADDR + OBST_REG_MODE, (uint32_t)(mode & 0x1));
}

/**
 * Utilizes output value from LFSR hardware block as a "seed" to be sent to the Obstacle Position hardware block
 *
 * uint8_t seed: Random value from LFSR to generate obstacle position details
 */
void hw_obstacle_set_seed(uint8_t seed){
	Xil_Out32(OBST_BASEADDR + OBST_REG_SEED, (uint32_t)seed);
}

/**
 * Function to update position of the obstacle in between new obstacle spawns
 */
void hw_obstacle_set_rect(ObstaclePosition o){
	uint32_t xy = ((uint32_t)o.y << 16 | (uint32_t)o.x);
	uint32_t wh = ((uint32_t)o.h << 16 | (uint32_t)o.w);

	Xil_Out32(OBST_BASEADDR + OBST_REG_XY, xy);
	Xil_Out32(OBST_BASEADDR + OBST_REG_WH, wh);
}

/**
 * Reads the current obstacle position and size from hardware registers and unpacks them into an ObstaclePosition struct
 */
ObstaclePosition hw_obstacle_read(void){
	ObstaclePosition o;
	uint32_t xy = Xil_In32(OBST_BASEADDR + OBST_REG_XY); // first 16 bits are x, second 16 bits are y
	uint32_t wh = Xil_In32(OBST_BASEADDR + OBST_REG_WH); // first 16 bits are w, second 16 bits are h

	// assign values from
	o.x = (uint16_t)(xy & 0xFFFF);
	o.y = (uint16_t)((xy >> 16) & 0xFFFF);
	o.w = (uint16_t)(wh & 0xFFFF);
	o.h = (uint16_t)((wh >> 16) & 0xFFFF);
	xil_printf("x=%u y=%u w=%u h=%u\r\n",
	           (unsigned int)o.x,
	           (unsigned int)o.y,
	           (unsigned int)o.w,
	           (unsigned int)o.h);
	return o;
}
