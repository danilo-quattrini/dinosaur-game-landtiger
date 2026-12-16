/****************************************Copyright (c)****************************************************
**                                      
**                                 http://www.powermcu.com
**
**--------------File Info---------------------------------------------------------------------------------
** File name:               main.c
** Descriptions:            The GLCD application function
**
**--------------------------------------------------------------------------------------------------------
** Created by:              AVRman
** Created date:            2010-11-7
** Version:                 v1.0
** Descriptions:            The original version
**
**--------------------------------------------------------------------------------------------------------
** Modified by:             Paolo Bernardi
** Modified date:           03/01/2020
** Version:                 v2.0
** Descriptions:            basic program for LCD and Touch Panel teaching
**
*********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
#include "GLCD/GameComponents.h"
#include "TouchPanel/TouchPanel.h"
#include "timer/timer.h"
#include "adc/adc.h"
#include "utils.h"
#include "game_func/game.h"

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

volatile Dino dino = {0};
int main(void)
{
	SystemInit();  												/* System Initialization (i.e., PLL)  */
	
	// Initialize the LCD in order to work with it
	LCD_Initialization();
	
	// Initialize the Touch Panel
	TP_Init();
	// TouchPanel_Calibrate();
	
	LCD_Clear(White); // Clear the screen into white
	
	// Define a new structure dino 
	dino.x = 10;
	dino.y = 220;
	dino.w = 20;
	dino.h = 40;
	
	LCD_DrawLine((uint16_t)260,(uint16_t)260,(uint16_t)0,(uint16_t)260,Black); // Draw the base line for the game
	LCD_DrawLine((uint16_t)261,(uint16_t)261,(uint16_t)0,(uint16_t)261,Black); // Draw the base line for the game
		
	uint32_t game_tick = ms_to_mr(20, TIMER0_FREQ, 0);
	init_timer(TIMER0, 0, 0, CONTROL_INTERRUPT | CONTROL_RESET, game_tick); 						    /* 500us * 25MHz = 1.25*10^3 = 0x4E2 */
	
	enable_timer(0);
	
	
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
