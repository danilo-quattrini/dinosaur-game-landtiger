/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
#include "GLCD/GameComponents.h"
#include "TouchPanel/TouchPanel.h"
#include "timer/timer.h"
#include "adc/adc.h"
#include "utils.h"
#include "game_func/game.h"
#include "button.h"

extern volatile Dino dino;
#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

int main(void)
{
	SystemInit();  												/* System Initialization (i.e., PLL)  */
	LCD_Initialization();									/* Initialize the LCD in order to work with it */
	TP_Init();														/* Initialize the touch panel */
	// TouchPanel_Calibrate(); <- To calibrate the panel
	
	BUTTON_init();												/* Initialize the button */
	LCD_Clear(White); 										/* Clear the screen into white */
	
	
	draw_dinosaur(&dino);									/*Draw the dinosaur player */
	draw_game_floor(230,230,0,230,Black); /* Draw the game floor in order to have a base for game*/
	
	
	draw_button(10,  235, 105, 70, "ADD TIME", Black, White, Black); /* Draw buttons */
	draw_button(125, 235, 105, 70, "STATS",  Black, White, Black);

	
	GUI_Text(10,  10, (uint8_t *)"10:00", Black, White);	 /* Write text for the time and points*/
	GUI_Text(190, 10, (uint8_t *)"00000", Black, White);
	
	uint32_t game_tick = ms_to_mr(10, TIMER0_FREQ, 0); 					/*Game tick of 10ms*/
	init_timer(TIMER0, 0, 0, CONTROL_INTERRUPT | CONTROL_RESET, game_tick);
		
	
	
	init_RIT(0x004C4B40);
	enable_RIT();
	
	
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);						
	
  while (1)	
  {
		__ASM("wfi");
  }
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
