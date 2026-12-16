#include "LPC17xx.h"

/* Rettangolo VUOTO (solo contorno) dato angolo in alto a sinistra (x, y), larghezza w, altezza h */
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

/* Rettangolo PIENO (riempito) */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

/* Quadrato VUOTO di lato L */
void LCD_DrawSquare(uint16_t x, uint16_t y, uint16_t side, uint16_t color);
/* Quadrato PIENO di lato L */
void LCD_FillSquare(uint16_t x, uint16_t y, uint16_t side, uint16_t color);