#ifndef GAME_H		/* Avoid to declare the same content multiple times*/
#define GAME_H
#include "LPC17xx.h"
#include "GLCD/GLCD.h"
#include "GLCD/GameComponents.h"

typedef struct {
	uint16_t x;
	uint16_t y;
	uint16_t w;
	uint16_t h;
	uint8_t jumps;
	uint16_t prevY;
	uint16_t color;
} Dino;

extern volatile Dino dino; 						/*Declare that the player exists somewhere outside this file*/
void draw_game_floor(uint16_t start_x, uint16_t start_y,uint16_t end_x, uint16_t end_y, uint16_t color);
void draw_dinosaur(volatile Dino *dino);
void jump_dinosaur(uint16_t high, uint16_t jumps);
void go_down_dinosaur();
#endif