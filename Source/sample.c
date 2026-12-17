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
	
	// Define a new structure dino 
	draw_dinosaur(&dino);
	draw_game_floor(260,260,0,260,Black); // Draw the game floor in order to have a base for game
		
	uint32_t game_tick = ms_to_mr(5, TIMER0_FREQ, 0); 					/*Game tick of 5ms*/
	uint32_t double_jump = ms_to_mr(2, TIMER0_FREQ, 0); 					/*If press the button after 150ms it's another jump*/
	uint32_t single_jump = ms_to_mr(3, TIMER0_FREQ, 0); 					/*If the button is not pressed for 200ms it's not a double jump*/
	init_timer(TIMER0, 0, 0, CONTROL_INTERRUPT | CONTROL_RESET, game_tick);
	init_timer(TIMER0, 0, 1, CONTROL_INTERRUPT, double_jump);	
	init_timer(TIMER0, 0, 2, CONTROL_INTERRUPT | CONTROL_RESET, single_jump);	
	enable_timer(TIMER0);
	
	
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
