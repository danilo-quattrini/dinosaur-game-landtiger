#include "game.h"
#include "assets.h"

volatile int score;
volatile int multiplier;
volatile int time_left;
volatile int tick_count;
volatile int speed;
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
	.x = 20,
	.y = 190,
	.vy = 0,
	.h = 40,
	.w = 20,
	.ground = 190,
	.jumps = MAX_JUMPS,				/* Jumps counter in order to perform at maximum 2 jumps*/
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
	tick_count = 0;
	speed = 1;
	game_state = INIT;
	LCD_Clear(White); 										/* Clear the screen into white */
	
	reset_dinosaur();													/* Reset the dinosaur to its intial position*/
	draw_dinosaur(&dino);									/*Draw the dinosaur player */
	draw_game_floor(0, FLOOR_Y, LCD_W - 1, FLOOR_Y, Black); /* Draw the game floor in order to have a base for game*/
	
	
	draw_button(10,  245, 105, 60, "ADD TIME", Black, White, Black); /* Draw buttons */
	draw_button(125, 245, 105, 60, "STATS",  Black, White, Black);

	
	GUI_Text(10,  10, (uint8_t *)"Time: 10", Black, White);	 /* Write text for the time and points*/
	GUI_Text(190, 10, (uint8_t *)"00000", Black, White);
	GUI_Text(170, 10, (uint8_t *)"x1", Black, White);
	
}
/******************************************************************************
** Function name:		reset_dinosaur
**
** Descriptions:		Reset the dinosaur to its initial position .
**
** parameters:			None
**						
** Returned value:		None
**
******************************************************************************/
void reset_dinosaur() {
	dino.x = 10;
	dino.y = 190;
	dino.vy = 0;
	dino.h = 40;
	dino.w = 20;
	dino.ground = 190;
	dino.jumps = MAX_JUMPS;		/* Jumps counter in order to perform at maximum 2 jumps*/
}
/******************************************************************************
** Function name:		jump_dinosaur
**
** Descriptions:		Jump the dinosaur in order to reach a specific height, wher
**									the height indicates how maximux can jump the dinosaur.
**
** parameters:			high, jumps
**						
** Returned value:		None
**
******************************************************************************/
void jump_dinosaur() {
	if(dino.jumps > 0) {
		dino.jumps--;
		dino.vy = JUMP_VELOCITY; /*Set velocity jump in order to make the dinosaur jump*/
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
		int16_t next_y;
    /* Do nothing in order to avoid flikering */
    if (dino.y == dino.ground && dino.vy == 0) {
        return;
    }

    /* Calcola la prossima posizione senza toccare ancora dino.y */
    next_y = (int16_t)dino.y + dino.vy;
    dino.vy += GRAVITY;

    /* Limite superiore schermo */
    if (next_y < CEILING_Y) {
        next_y = CEILING_Y;
        if (dino.vy < 0) {
            dino.vy = 0;
        }
    }

    /* Atterraggio sul pavimento: ricarica i 2 salti */
    if (next_y >= (int16_t)dino.ground) {
        next_y = (int16_t)dino.ground;
        dino.vy = 0;
        dino.jumps = MAX_JUMPS;
    }

    /* Cancella -> Aggiorna -> Disegna SOLO se Y è cambiata davvero */
    if (next_y != (int16_t)dino.y) {
        dino.color = White;
        draw_dinosaur(&dino);

        dino.y = (uint16_t)next_y;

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
