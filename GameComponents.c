#include <GLCD.h>
#include <string.h>
#define FONT_W  8
#define FONT_H  16
extern volatile int tick_count;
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

/* Draw button function to draw a system button*/
void draw_button(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                 const char *text,
                 uint16_t border_color, uint16_t bg_color, uint16_t text_color)
{
    uint16_t len;
    uint16_t text_w;
    uint16_t text_x, text_y;
	
    if (w == 0 || h == 0) {
        return;
    }

    LCD_FillRect(x, y, w, h, bg_color);

    /* 2. Disegna il bordo sopra lo sfondo */
    LCD_DrawRect(x, y, w, h, border_color);

    /* 3. Centra e stampa il testo se presente */
    if (text != NULL && text[0] != '\0') {
        len    = (uint16_t)strlen(text);
        text_w = len * FONT_W;

        /* Evita underflow se il bottone è più stretto/basso del testo */
        text_x = (w > text_w) ? (x + (w - text_w) / 2) : x;
        text_y = (h > FONT_H) ? (y + (h - FONT_H) / 2) : y;

        /* Cast a (uint8_t *) perché nella libreria PowerMCU GUI_Text usa uint8_t * */
        GUI_Text(text_x, text_y, (uint8_t *)text, text_color, bg_color);
    }
}
/******************************************************************************
** Function name:		change_time
**
** Descriptions:		Change the timer in order to display the new value in the UI
**
** parameters:			time: the new time to show in the UI
**									
**						
** Returned value:		None
**
******************************************************************************/
void change_time(int time) {
		char num_str[12];
		char label_str[24];
		char final_str[25];
		
		int_to_str(time, num_str);
		concat_strings(label_str, "Time: ", num_str);  /* e.g. "Time: 9" */
		concat_strings(final_str, label_str, " ");     /* e.g. "Time: 9 " (clears old digit) */

		GUI_Text(10, 10, (uint8_t *)final_str, Black, White);
}