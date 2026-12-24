#ifndef GAME_H		/* Avoid to declare the same content multiple times*/
#define GAME_H
#include "LPC17xx.h"
#include "GLCD/GLCD.h"
#include "GLCD/GameComponents.h"
#include "../utils.h"
#include "../timer/timer.h"

#define MAX_JUMPS      2
#define JUMP_VELOCITY  (-18)   /* negative going up, positive going down */
#define GRAVITY        3       /* positive = going down */
#define CEILING_Y      30      /* limit to avoid to cover points and time */

/* Obstacle calibration (tied to jump physics) */
#define MAX_OBSTACLES    3
#define OBSTACLE_W       12      /* narrower than 20px so jumps clear comfortably */
#define OBSTACLE_H_LOW   30      /* Blue: well below single-jump peak (63 px) */
#define OBSTACLE_H_HIGH  85      /* Red: above 63 px, below double-jump peak (126 px) */
#define SPAWN_X          (LCD_W - OBSTACLE_W) /* 228: strictly inside 0..239 */
#define JUMP_TICKS       14      /* full single-jump duration incl. press tick */
#define GAP_RANGE        55      /* random extra gap above minimum */

/* Set to 1 while debugging repeatable sequences, 0 for normal play */
#define USE_FIXED_SEED   1
#define FIXED_SEED_VAL   12345U

typedef enum {
	INIT = 1,
	RUNNING = 2,
	PAUSED = 3,
	GAME_OVER = 4
} GameState;

typedef struct {
	int16_t x;
	int16_t y;
	int16_t vy;
	int16_t w;
	int16_t h;
	uint8_t jumps;
	uint16_t ground;
	uint16_t color;
} Dino;

typedef struct {
	int16_t x;
	int16_t y;
	int16_t w;
	int16_t h;
	int8_t type; 	/*It defines if the obstacle is HIGH = 1 or LOW = 0 means require 2 jumps or not*/
	int8_t active;
	uint8_t scored;
	uint16_t color;
} Obstacle;

/*==== GAME GLOBAL VARIABLES ====*/
extern volatile GameState game_state; 						/*Declare game state that changes in the game*/
extern volatile Dino dino; 											/*Declare that the player exists somewhere outside this file*/
extern volatile Obstacle obstacles[MAX_OBSTACLES];
extern volatile uint8_t spawn_allowed;
extern volatile uint32_t rng_seed;
extern volatile int score;
extern volatile int multiplier;
extern volatile int time_left;
extern volatile int tick_count;
extern volatile int speed;
extern volatile uint32_t game_tick;

/*==== GAME FUNCTIONS ====*/
void reset_obstacles();
void reset_dinosaur();
void game_reset();
void jump_dinosaur();
void go_down_dinosaur();
void seed_rng(uint32_t s);
uint16_t get_step_px(void);
static uint16_t pick_next_gap(uint16_t step_px);
void update_obstacles(void);
#endif