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
	.x = 10.0f,
	.y = 190.0f,
	.vy = 0.0f,
	.h = 40,
	.w = 20,
	.prevY = 190,
	.jumps = 1,
	.color = Green
};

/******************************************************************************
** Structure name: Dino
**
** Descriptions:		The dinosaur of the game
**
** parameters:			x, y, h, w, prevY, color
**						
**
******************************************************************************/
volatile Obstacle obstacle = {
	.x = 250,
	.y = 190,
	.h = 40,
	.w = 20,
	.active = 1,
	.prevX = 250,
	.type = 0,
	.color = Red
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

/******************************************************************************
** Function name:		draw_dinosaur
**
** Descriptions:		Jump the dinosaur
**
** parameters:			high, jumps
**						
** Returned value:		None
**
******************************************************************************/
void jump_dinosaur(uint16_t high, uint16_t jumps) {
	const float GRAVITY = +9.81f;             // m/s^2 (positive pulls up)
  const float dt = 0.25f;                  // Time step (~60 FPS)
	
	if(dino.y == dino.prevY) {
		dino.vy = 35.0f;
	}
	
	if(dino.y > 0.0f || dino.vy >= 0.0f) {
		dino.color = White;
		draw_dinosaur(&dino);
		dino.vy += GRAVITY * dt;
		dino.y -= (dino.vy * dt);
		if(dino.y < 0.0f) {
			dino.y = 0.0f;
		}
		dino.color = Green;
		draw_dinosaur(&dino);
	}
}

/******************************************************************************
** Function name:		go_down_dinosaur
**
** Descriptions:		Make the dinosaur go down
**
** parameters:			None
**						
** Returned value:		None
**
******************************************************************************/
void go_down_dinosaur() {
	const float GRAVITY = +9.81f;             // m/s^2 (negative pulls down)
  const float dt = 0.25f;                  // Time step (~60 FPS)
	dino.vy = 0;														// Set velocity to 0
	if(dino.y <= dino.prevY){
		dino.color = White;
		draw_dinosaur(&dino);
		dino.vy += GRAVITY * dt;
		dino.y += (dino.vy * dt);
		if(dino.y >= dino.prevY) {
			dino.y = dino.prevY;
			dino.vy = 0.0f;
		}
		dino.color = Green;
		draw_dinosaur(&dino);
	}
}

/******************************************************************************
** Function name:		move_obstacle
**
** Descriptions:		Move the obstacle from right to left
**
** parameters:			step: how many steps the obstacle is going to move
**									speed: the velocity of the obstacle to move
**						
** Returned value:		None
**
******************************************************************************/
void move_obstacle(uint16_t step, uint16_t speed) {
	obstacle.color = White;
	draw_obstacle(&obstacle);
	obstacle.x -= (speed * step);
	obstacle.color = Red;
	draw_obstacle(&obstacle);
}
