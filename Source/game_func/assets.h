#ifndef ASSETS_H		/* Avoid to declare the same content multiple times*/
#define ASSETS_H
#include "LPC17xx.h"
#include "GLCD/GLCD.h"
#include "GLCD/GameComponents.h"
#include "game.h"

void draw_game_floor(uint16_t start_x, uint16_t start_y,uint16_t end_x, uint16_t end_y, uint16_t color);
void draw_obstacle(volatile Obstacle *obstacle); 
void draw_dinosaur(volatile Dino *dino);

#endif