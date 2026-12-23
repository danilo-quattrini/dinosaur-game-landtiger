#ifndef ASSETS_H		/* Avoid to declare the same content multiple times*/
#define ASSETS_H
#include "LPC17xx.h"
#include "GLCD/GLCD.h"
#include "GLCD/GameComponents.h"
#include "game.h"
#define LCD_W            240
#define FLOOR_Y          230   /* Main horizon line Y coordinate */
#define FLOOR_SPEED      3     /* Pixels shifted left per Timer0 tick */
#define FLOOR_PATTERN_W  280   /* Wider than LCD_W so items enter/exit cleanly */
#define FLOOR_FG_COLOR   Black
#define FLOOR_BG_COLOR   White
#define NUM_PEBBLES  (sizeof(floor_pebbles) / sizeof(floor_pebbles[0]))
#define NUM_BUMPS    (sizeof(floor_bumps) / sizeof(floor_bumps[0]))

static void draw_floor_bump(int x, uint8_t is_dip, uint16_t fg, uint16_t bg, uint8_t erase);
static void draw_hseg(int x, uint16_t y, int w, uint16_t color);
static void render_floor_details(int scroll, uint16_t fg, uint16_t bg, uint8_t erase);
void draw_game_floor(uint16_t start_x, uint16_t start_y,uint16_t end_x, uint16_t end_y, uint16_t color);
void move_floor(int tick);
void draw_obstacle(volatile Obstacle *obstacle); 
void draw_dinosaur(volatile Dino *dino);

#endif