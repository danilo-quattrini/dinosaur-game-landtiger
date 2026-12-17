#include "game.h"

/******************************************************************************
** Structure name: Dino
**
** Descriptions:		The dinosaur of the game
**
** parameters:			x, y, h, w, prevY, color
**						
**
******************************************************************************/
volatile Dino dino = {
	.x = 10,
	.y = 220,
	.h = 40,
	.w = 20,
	.prevY = 220,
	.jumps = 1,
	.color = Green
};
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
** parameters:			start_x, start_y, end_x, end_y, color
**						
** Returned value:		None
**
******************************************************************************/
void draw_dinosaur(volatile Dino *dino) {
	LCD_DrawRect(dino->x, dino->y, dino->w, dino->h, dino->color);
}

/******************************************************************************
** Function name:		draw_dinosaur
**
** Descriptions:		Draw the player "Dinosaur"
**
** parameters:			start_x, start_y, end_x, end_y, color
**						
** Returned value:		None
**
******************************************************************************/
void jump_dinosaur(uint16_t high, uint16_t jumps) {
	dino.color = White;
	draw_dinosaur(&dino);
	dino.y -= (high * jumps);
	dino.color = Green;
	draw_dinosaur(&dino);
}

/******************************************************************************
** Function name:		draw_dinosaur
**
** Descriptions:		Draw the player "Dinosaur"
**
** parameters:			start_x, start_y, end_x, end_y, color
**						
** Returned value:		None
**
******************************************************************************/
void go_down_dinosaur() {
	dino.color = White;
	draw_dinosaur(&dino);
	dino.y = dino.prevY;
	dino.color = Green;
	draw_dinosaur(&dino);
}