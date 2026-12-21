#ifndef GAMECOMPONETNS_H
#define GAMECOMPONETNS_H
#include "LPC17xx.h"

void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);	/* Rettangolo VUOTO (solo contorno) dato angolo in alto a sinistra (x, y), larghezza w, altezza h */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);	/* Rettangolo PIENO (riempito) */
void LCD_DrawSquare(uint16_t x, uint16_t y, uint16_t side, uint16_t color);	 /* Quadrato VUOTO di lato L */
void LCD_FillSquare(uint16_t x, uint16_t y, uint16_t side, uint16_t color);	/* Quadrato PIENO di lato L */
void draw_button(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                 const char *text,
                 uint16_t border_color, uint16_t bg_color, uint16_t text_color); /* Disegna i bottoni sul display*/
void change_time(int time_left); /*Change the timer UI in order to decrement it*/ 
#endif