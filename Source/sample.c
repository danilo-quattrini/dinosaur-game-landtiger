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
	init_RIT(0x004C4B40); /*Initialize the RIT*/
	enable_RIT();
	
	game_reset();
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
