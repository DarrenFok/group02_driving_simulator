#ifndef SPRITE_CAR_H
#define SPRITE_CAR_H

#include <stdint.h>

#define CAR_W 8
#define CAR_H 8
#define SPRITE_TRANSPARENT 0x00FF00FF  // transparency

extern const uint32_t car_sprite[CAR_H * CAR_W];

#endif
