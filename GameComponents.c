#include <GLCD.h>

/* Rettangolo VUOTO (solo contorno) dato angolo in alto a sinistra (x, y), larghezza w, altezza h */
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    LCD_DrawLine(x,         y,         x + w - 1, y,         color); /* Lato superiore */
    LCD_DrawLine(x,         y + h - 1, x + w - 1, y + h - 1, color); /* Lato inferiore */
    LCD_DrawLine(x,         y,         x,         y + h - 1, color); /* Lato sinistro  */
    LCD_DrawLine(x + w - 1, y,         x + w - 1, y + h - 1, color); /* Lato destro    */
}

/* Rettangolo PIENO (riempito) */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    uint16_t i;
    for (i = 0; i < h; i++) {
        LCD_DrawLine(x, y + i, x + w - 1, y + i, color);
    }
}

/* Quadrato VUOTO di lato L */
void LCD_DrawSquare(uint16_t x, uint16_t y, uint16_t side, uint16_t color) {
    LCD_DrawRect(x, y, side, side, color);
}

/* Quadrato PIENO di lato L */
void LCD_FillSquare(uint16_t x, uint16_t y, uint16_t side, uint16_t color) {
    LCD_FillRect(x, y, side, side, color);
}