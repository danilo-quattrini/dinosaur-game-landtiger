#include "game.h"
typedef struct {
	uint16_t x;
	uint16_t y;
	uint16_t w;
	uint16_t h;
	uint8_t jumps;
	uint16_t prevY;
} Dino;

extern volatile Dino dino;
