#include "assets.h"

typedef struct {
    int16_t x;       /* Horizontal position in [0, FLOOR_PATTERN_W - 1] */
    int8_t  dy;      /* Pixels below FLOOR_Y */
    uint8_t w;       /* Dash/pebble width in pixels */
} FloorPebble;

typedef struct {
    int16_t x;       /* Horizontal position in [0, FLOOR_PATTERN_W - 1] */
    uint8_t is_dip;  /* 0 = small hill above line, 1 = shallow dip below line */
} FloorBump;

/* Sparse dirt dashes and specks underneath the horizon */
static const FloorPebble floor_pebbles[] = {
    {  12, 3, 4 }, {  28, 6, 2 }, {  42, 2, 2 }, {  68, 5, 5 },
    {  86, 3, 2 }, { 104, 7, 3 }, { 122, 4, 6 }, { 145, 2, 2 },
    { 162, 6, 4 }, { 180, 3, 2 }, { 202, 8, 3 }, { 218, 4, 5 },
    { 238, 2, 2 }, { 255, 6, 3 }, { 268, 3, 4 }
};

/* Occasional contour breaks along the horizon line */
static const FloorBump floor_bumps[] = {
    {  52, 0 },  /* 10px wide hill rising 2px above FLOOR_Y */
    { 188, 1 }   /* 8px wide shallow dip dropping 2px below FLOOR_Y */
};
static int prev_floor_scroll = -1;

/* Draw a horizontal segment safely clipped to [0, LCD_W - 1] */
static void draw_hseg(int x, uint16_t y, int w, uint16_t color)
{
    int x0 = x;
    int x1 = x + w - 1;

    if (w <= 0 || x1 < 0 || x0 >= LCD_W) {
        return;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 >= LCD_W) {
        x1 = LCD_W - 1;
    }

    LCD_DrawLine((uint16_t)x0, y, (uint16_t)x1, y, color);
}

/* Draw or erase one hill/dip contour along FLOOR_Y */
static void draw_floor_bump(int x, uint8_t is_dip, uint16_t fg, uint16_t bg, uint8_t erase)
{
    uint16_t detail_color = erase ? bg : fg;
    uint16_t line_color   = erase ? fg : bg;  /* Restores horizon line when erasing */

    if (!is_dip) {
        /* 10px wide hill rising 2px above FLOOR_Y */
        draw_hseg(x + 2, FLOOR_Y,     6, line_color);
        draw_hseg(x + 2, FLOOR_Y - 1, 1, detail_color);
        draw_hseg(x + 7, FLOOR_Y - 1, 1, detail_color);
        draw_hseg(x + 3, FLOOR_Y - 2, 4, detail_color);
    } else {
        /* 8px wide dip dropping 2px below FLOOR_Y */
        draw_hseg(x + 1, FLOOR_Y,     6, line_color);
        draw_hseg(x + 1, FLOOR_Y + 1, 1, detail_color);
        draw_hseg(x + 6, FLOOR_Y + 1, 1, detail_color);
        draw_hseg(x + 2, FLOOR_Y + 2, 4, detail_color);
    }
}

/******************************************************************************
** Function name:		render_floor_details
**
** Descriptions:		Draw or erase all scrolling pebbles and bumps for a given scroll offset
**
** parameters:			scrool, fg, bg, erease
**						
** Returned value:		None
**
******************************************************************************/
static void render_floor_details(int scroll, uint16_t fg, uint16_t bg, uint8_t erase)
{
    uint16_t i;
    int x;
    uint16_t pebble_color = erase ? bg : fg;

    for (i = 0; i < NUM_PEBBLES; i++) {
        x = (int)floor_pebbles[i].x - scroll;
        if (x < -(int)floor_pebbles[i].w) {
            x += FLOOR_PATTERN_W;
        }
        draw_hseg(x, (uint16_t)(FLOOR_Y + floor_pebbles[i].dy), floor_pebbles[i].w, pebble_color);
    }

    for (i = 0; i < NUM_BUMPS; i++) {
        x = (int)floor_bumps[i].x - scroll;
        if (x < -10) {
            x += FLOOR_PATTERN_W;
        }
        draw_floor_bump(x, floor_bumps[i].is_dip, fg, bg, erase);
    }
}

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
void draw_game_floor(uint16_t start_x, uint16_t start_y, uint16_t end_x, uint16_t end_y, uint16_t color)
{
    uint16_t tmp;

    /* Normalize X order and keep within 0..239 */
    if (start_x > end_x) {
        tmp = start_x;
        start_x = end_x;
        end_x = tmp;
    }
    if (end_x >= LCD_W) {
        end_x = LCD_W - 1;
    }

    LCD_DrawLine(start_x, start_y, end_x, end_y, color);

    prev_floor_scroll = 0;
    render_floor_details(0, color, FLOOR_BG_COLOR, 0);
}

/******************************************************************************
** Function name:		move_floor
**
** Descriptions:		Move the game floor
**
** parameters:			tick
**						
** Returned value:		None
**
******************************************************************************/
void move_floor(int tick)
{
    int scroll = (int)(((uint32_t)tick * FLOOR_SPEED) % FLOOR_PATTERN_W);

    if (prev_floor_scroll < 0) {
        LCD_DrawLine(0, FLOOR_Y, LCD_W - 1, FLOOR_Y, FLOOR_FG_COLOR);
    } else {
        /* 1. Erase previous pebbles and bumps */
        render_floor_details(prev_floor_scroll, FLOOR_FG_COLOR, FLOOR_BG_COLOR, 1);
    }

    /* 2. Draw pebbles and bumps at their shifted position */
    render_floor_details(scroll, FLOOR_FG_COLOR, FLOOR_BG_COLOR, 0);
    prev_floor_scroll = scroll;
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