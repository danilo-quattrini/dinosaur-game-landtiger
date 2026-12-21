#include "game.h"
volatile int score;
volatile int multiplier;
volatile int time_left;
volatile int tick_count;
/******************************************************************************
** Structure name: GameState
**
** Descriptions:		The game state define how is the situation of the game going on
**
** parameters:			INIT, RUNNING, PAUSED, STATS, GAME_OVER
**						
**
******************************************************************************/
volatile GameState game_state = INIT;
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
	.jumps = 0,
	.color = Green
};

/******************************************************************************
** Structure name: Obstalce
**
** Descriptions:		The obstalces that are present in the game
**
** parameters:			x, y, h, w, active, type prevX, color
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
** Function name:		game_reset
**
** Descriptions:		Reset the game to the initial state
**
** parameters:			None
**						
** Returned value:		None
**
******************************************************************************/
void game_reset() {
	score = 0;
	time_left = 10;
	multiplier = 1;
	tick_count = 1;
	game_state = INIT;
	LCD_Clear(White); 										/* Clear the screen into white */
	
	
	draw_dinosaur(&dino);									/*Draw the dinosaur player */
	draw_game_floor(230,230,0,230,Black); /* Draw the game floor in order to have a base for game*/
	
	
	draw_button(10,  245, 105, 60, "ADD TIME", Black, White, Black); /* Draw buttons */
	draw_button(125, 245, 105, 60, "STATS",  Black, White, Black);

	
	GUI_Text(10,  10, (uint8_t *)"Time: 10", Black, White);	 /* Write text for the time and points*/
	GUI_Text(190, 10, (uint8_t *)"00000", Black, White);
	GUI_Text(170, 10, (uint8_t *)"x1", Black, White);
	
	uint32_t game_tick = ms_to_mr(50, TIMER0_FREQ, 0); 					/*Game tick of 50ms*/
	uint32_t game_time = ms_to_mr(500, TIMER0_FREQ, 0); 						/*Game time of 1s*/
	init_timer(TIMER0, 0, 1, CONTROL_INTERRUPT | CONTROL_RESET, game_time);
	init_timer(TIMER0, 0, 0, CONTROL_INTERRUPT, game_tick); /*Initialize the timer for the 50ms */
	
}
/******************************************************************************
** Function name:		jump_dinosaur
**
** Descriptions:		Jump the dinosaur
**
** parameters:			high, jumps
**						
** Returned value:		None
**
******************************************************************************/
void jump_dinosaur() {
	const float GRAVITY = -25.0f;             // m/s^2 (positive pulls up)
  const float dt = 0.25f;                  // Time step (~60 FPS)
	uint16_t old_y = 0;
	
	if(dino.y == dino.prevY) {
		dino.vy = 60.0f;
	}
	
	if(dino.y > 0.0f && dino.vy >= 0.0f) {
		old_y = (uint16_t)dino.y;
		dino.vy -= GRAVITY * dt;
		dino.y -= (dino.vy * dt);								/* Implements the gravity in order to move the dinosaur up*/
		
		if(dino.y < 0.0f) {										 /*Avoid do go out of the display*/
			dino.y = 0.0f;
		}
	}
	
	if(old_y > (uint16_t) dino.y) {									/*Check only if the position of the dinasour it's changed*/
		dino.color = White;
		draw_dinosaur(&dino);
	} 
	dino.color = Green;	
	draw_dinosaur(&dino);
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
	uint16_t old_y = 0;
	
	if(dino.y < dino.prevY){
		old_y = (uint16_t)dino.y;
		dino.vy += GRAVITY * dt;
		dino.y += (dino.vy * dt);
		if(dino.y >= dino.prevY) {
			dino.y = dino.prevY;
			dino.vy = 0.0f;
		}	
	}
	if(old_y < (uint16_t) dino.y) {									/*Check only if the position of the dinasour it's changed*/
		dino.color = White;
		draw_dinosaur(&dino);
	} 
	dino.color = Green;	
	draw_dinosaur(&dino);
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
