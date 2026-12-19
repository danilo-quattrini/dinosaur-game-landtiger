#include "assets.h"
/******************************************************************************
** Function name:		draw_game_floow
**
** Descriptions:		Draw the game floor in order to place the player into a surface
**
** parameters:			start_x, start_y, end_x, end_y, color
**						
** Returned value:		None
**
******************************************************************************/
void draw_game_floor(uint16_t start_x, uint16_t start_y,uint16_t end_x, uint16_t end_y, uint16_t color) {
	LCD_DrawLine(start_x,start_y,end_x,end_y,color); // Draw the base line for the game
	LCD_DrawLine(start_x + 1, start_y + 1, end_x, end_y + 1,color); // Draw the base line for the game
}

/******************************************************************************
** Function name:		draw_dinosaur
**
** Descriptions:		Draw the player "Dinosaur"
**
** parameters:			Dino *dino
**						
** Returned value:		None
**
******************************************************************************/
void draw_dinosaur(volatile Dino *dino) {
	LCD_DrawRect(dino->x, dino->y, dino->w, dino->h, dino->color);
}
/******************************************************************************
** Function name:		draw_obstacle
**
** Descriptions:		Draw the enemy "Obstacle"
**
** parameters:			Obstacle *obstacle
**						
** Returned value:		None
**
******************************************************************************/
void draw_obstacle(volatile Obstacle *obstacle) {
	LCD_DrawRect(obstacle->x, obstacle->y, obstacle->w, obstacle->h, obstacle->color);
}