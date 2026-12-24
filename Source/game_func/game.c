#include "game.h"
#include "assets.h"

volatile Obstacle obstacles[MAX_OBSTACLES];
volatile uint8_t spawn_allowed = 1;
volatile uint32_t rng_seed = FIXED_SEED_VAL;
static uint16_t next_gap = 0;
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
	.h = 40,
	.w = 20,
	.active = 0,
	.type = 0,			/*Type is LOW by default*/
	.color = Blue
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
	
	reset_obstacles();													/* Reset the dinosaur to its intial position*/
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
** Function name:		reset_obstacles
**
** Descriptions:		Reset all the obstacles that are present in the game.
**
** parameters:			None
**						
** Returned value:		None
**
******************************************************************************/
void reset_obstacles(void) {
	int i;
	for (i = 0; i < MAX_OBSTACLES; i++) {
		obstacles[i].x = 0;
		obstacles[i].y = 0;
		obstacles[i].w = OBSTACLE_W;
		obstacles[i].h = OBSTACLE_H_LOW;
		obstacles[i].type = 0;
		obstacles[i].active = 0;
		obstacles[i].scored = 0;
		obstacles[i].color = Blue;
	}
	spawn_allowed = 1;
	next_gap = pick_next_gap(get_step_px());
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
	dino.vy = 0;
	dino.h = 40;
	dino.w = 20;
	dino.ground = FLOOR_Y - dino.h;
	dino.y = dino.ground;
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

    /* Calculate the next move of the dino.y */
    next_y = (int16_t)dino.y + dino.vy;
    dino.vy += GRAVITY;

    /* upper limit of the screen */
    if (next_y < CEILING_Y) {
        next_y = CEILING_Y;
        if (dino.vy < 0) {
            dino.vy = 0;
        }
    }

    /* Floor landing and reload the jumps from 0 to 2 */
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
** Function name:		generate_obstacle
**
** Descriptions:		Generate an obstacle to a random position that should be
**									a coordinate x greater than the coordinate of the dinosaur x
**									where it's place and should be visible on the screen in order
**									to jump over it.
**
** parameters:			random_position: a value from 50 to 220
**						
** Returned value:		Obstacle obstacle to generate
**
******************************************************************************/
Obstacle generate_obstacle(uint16_t random_position, uint16_t obstacle_type) {
	if(obstacle_type == 1) { 
		obstacle.h = 60;
		obstacle.type = 1;
	}
	obstacle.x = random_position;
	obstacle.y = FLOOR_Y - obstacle.h; 
	obstacle.active = 1;
	return obstacle;
}

/*==== RNG (Linear Congruential Generator, no rand()) ====*/
void seed_rng(uint32_t s) {
#if USE_FIXED_SEED
	(void)s;
	rng_seed = FIXED_SEED_VAL;
#else
	rng_seed = (s != 0U) ? s : FIXED_SEED_VAL;
#endif
}

static uint32_t lcg_next(void) {
	rng_seed = rng_seed * 1664525U + 1013904223U;
	return (rng_seed >> 16); /* shift out weak low bits */
}

/*==== Speed -> pixels per tick (single source of speed scaling) ====*/
uint16_t get_step_px(void) {
	if (speed == 2) {
		return 6;
	} else if (speed >= 3) {
		return 8;
	}
	return 4; /* speed 1 (default) */
}

static uint16_t pick_next_gap(uint16_t step_px) {
	uint16_t min_gap = (uint16_t)(dino.w + (JUMP_TICKS * step_px) + 4);
	return (uint16_t)(min_gap + (lcg_next() % GAP_RANGE));
}

/*==== Find a free slot, configure from type & floor, draw once ====*/
static void spawn_obstacle(uint8_t type) {
	int i;
	for (i = 0; i < MAX_OBSTACLES; i++) {
		if (!obstacles[i].active) {
			obstacles[i].type = (int8_t)type;
			obstacles[i].w = OBSTACLE_W;
			obstacles[i].h = (type == 1) ? OBSTACLE_H_HIGH : OBSTACLE_H_LOW;
			obstacles[i].color = (type == 1) ? Red : Blue;
			obstacles[i].x = SPAWN_X;
			obstacles[i].y = (int16_t)(FLOOR_Y - obstacles[i].h);
			obstacles[i].scored = 0;
			obstacles[i].active = 1;

			draw_obstacle((Obstacle *)&obstacles[i]);
			return;
		}
	}
}

/*==== Move all active obstacles, despawn at left edge, spawn by gap ====*/
void update_obstacles(void) {
	int i;
	int16_t next_x;
	int16_t rightmost_edge = -1;
	uint8_t any_active = 0;
	uint16_t step_px = get_step_px();

	/* 1. Move and despawn active obstacles */
	for (i = 0; i < MAX_OBSTACLES; i++) {
		if (!obstacles[i].active) {
			continue;
		}

		/* Erase at old valid position (>= 0) */
		obstacles[i].color = White;
		draw_obstacle((Obstacle *)&obstacles[i]);

		next_x = (int16_t)(obstacles[i].x - step_px);

		/* Despawn once reaching the left edge: never draw negative x */
		if (next_x <= 0) {
			obstacles[i].active = 0;
			continue;
		}

		obstacles[i].x = next_x;
		obstacles[i].color = (obstacles[i].type == 1) ? Red : Blue;
		draw_obstacle((Obstacle *)&obstacles[i]);

		/* Track trailing edge of the rightmost active obstacle */
		any_active = 1;
		if ((obstacles[i].x + obstacles[i].w) > rightmost_edge) {
			rightmost_edge = (int16_t)(obstacles[i].x + obstacles[i].w);
		}
	}

	/* 2. Spawn when allowed and gap condition is met */
	if (spawn_allowed) {
		if (!any_active || (SPAWN_X - rightmost_edge) >= (int16_t)next_gap) {
			spawn_obstacle((uint8_t)(lcg_next() % 2U));
			next_gap = pick_next_gap(step_px);
		}
	}
}