#ifndef GAME_H		/* Avoid to declare the same content multiple times*/
#define GAME_H
#include "LPC17xx.h"
#include "GLCD/GLCD.h"
#include "GLCD/GameComponents.h"
#include "../utils.h"
#include "../timer/timer.h"

typedef enum {
	INIT = 1,
	RUNNING = 2,
	PAUSED = 3,
	GAME_OVER = 4
} GameState;

typedef struct {
	float x;
	float y;
	float vx;
	float vy;
	uint16_t w;
	uint16_t h;
	uint8_t jumps;
	float prevY;
	uint16_t color;
} Dino;

typedef struct {
	uint16_t x;
	uint16_t y;
	uint16_t w;
	uint16_t h;
	uint8_t type; 	/*It defines if the obstacle is HIGH = 1 or LOW = 0 means require 2 jumps or not*/
	uint8_t active;
	uint16_t prevX;
	uint16_t color;
} Obstacle;

/*==== GAME GLOBAL VARIABLES ====*/
extern volatile GameState game_state; 						/*Declare game state that changes in the game*/
extern volatile Dino dino; 											/*Declare that the player exists somewhere outside this file*/
extern volatile Obstacle obstacle; 						/*Declare that the obstacle exists somewhere outside this file*/
extern volatile int score;
extern volatile int multiplier;
extern volatile int time_left;
extern volatile int tick_count;

/*==== GAME FUNCTIONS ====*/
void game_reset();
void jump_dinosaur();
void go_down_dinosaur();
void move_obstacle(uint16_t step, uint16_t speed); 
#endif