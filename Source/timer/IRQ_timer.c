/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "timer.h"
#include "../led/led.h"
#include "../utils.h"
#include "game.h"
#include "assets.h"
#include "../GLCD/GameComponents.h"
#include "functions.h"
#include "adc/adc.h"

extern volatile Dino dino;
volatile uint8_t is_k2 = 0;
volatile int target_speed = 0;
/******************************************************************************
** Function name:		check_game_speed
**
** Descriptions:		This function will check periodically the value of the 
**									potentiometer in order to change the timer0 speed
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
static void check_game_speed() {
	uint32_t game_new_speed;
	if(target_speed != speed) {
		if(speed == 1){
			game_new_speed = game_tick;
		} else if(speed == 2){
			game_new_speed = (game_tick * 7) / 10;
		} else if(speed == 3) {
			game_new_speed = (game_tick * 4) / 10;
		}
		
		LPC_TIM0->MR0 = game_new_speed;
		LPC_TIM0->TC = 0;
		target_speed = speed;
	}
}
/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER0_IRQHandler (void)
{
	if(LPC_TIM0->IR & 1) 			 // MR0
	{
		if(game_state == RUNNING) {
			ADC_start_conversion();
			check_game_speed();
			if(is_k2 == 1) {
				is_k2 = 0;
				jump_dinosaur();
			} else {
				go_down_dinosaur();
			}
			tick_count++;
			move_floor(tick_count);
			
		}
		LPC_TIM0->IR = 1;				 //clear interrupt flag
	}
	else if(LPC_TIM0->IR & 2){ // MR1	
		// your code
		LPC_TIM0->IR = 2;				 // clear interrupt flag 
	}
	else if(LPC_TIM0->IR & 4){ // MR2	
		LPC_TIM0->IR = 4;				 // clear interrupt flag 
	}
	else if(LPC_TIM0->IR & 8){ // MR3
		// your code	
		LPC_TIM0->IR = 8;				 // clear interrupt flag 
	}
	
  return;
}

/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{
	if(LPC_TIM1->IR & 1) 	  	 // MR0
	{ 
		/*
			This will be activate only if the game_stae is in mode RUNNING
			INIT -> NOT DECREMENT -> ENABLE
			RUNNING -> DECREMENT
			Every 1s the interrupt will update the
			gui text decrementing the time_left from 
			i seconds to i - 1  seconds. This until
			the game_time is 0.
		
			If time_left == 0 then
			it will show GAME OVER for 2s and then
			restart the game (mayber later see the stats)
		*/
		if(game_state == RUNNING) {
			if(time_left > 0){
				time_left--;
				change_time(time_left);
			}
		}	
		LPC_TIM1->IR = 1;				 //clear interrupt flag
	}
	else if(LPC_TIM1->IR & 2){ // MR1
		// your code	
		LPC_TIM1->IR = 2;				 // clear interrupt flag 
	}
	else if(LPC_TIM1->IR & 4){ // MR2
		// your code	
		LPC_TIM1->IR = 4;				 // clear interrupt flag 
	}
	else if(LPC_TIM1->IR & 8){ // MR3
		// your code	
		LPC_TIM1->IR = 8;				 // clear interrupt flag 
	} 

	return;
}

/******************************************************************************
** Function name:		Timer2_IRQHandler
**
** Descriptions:		Timer/Counter 2 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER2_IRQHandler (void)
{
	if(LPC_TIM2->IR & 1) 	   	 // MR0
	{ 
		// your code	
		LPC_TIM2->IR = 1;				 //clear interrupt flag
	}
	else if(LPC_TIM2->IR & 2){ // MR1
		// your code	
		LPC_TIM2->IR = 2;				 // clear interrupt flag 
	}	
	else if(LPC_TIM2->IR & 4){ // MR2
		// your code	
		LPC_TIM2->IR = 4;				 // clear interrupt flag 
	}
	else if(LPC_TIM2->IR & 8){ // MR3
		// your code	
		LPC_TIM2->IR = 8;				 // clear interrupt flag 
	} 
	
  return;
}


/******************************************************************************
** Function name:		Timer3_IRQHandler
**
** Descriptions:		Timer/Counter 3 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER3_IRQHandler (void)
{
	if(LPC_TIM3->IR & 1) 		   // MR0
	{ 
		// your code	
		LPC_TIM3->IR = 1;				 //clear interrupt flag
	}
	else if(LPC_TIM3->IR & 2){ // MR1
		// your code	
		LPC_TIM3->IR = 2;				 // clear interrupt flag 
	}
	else if(LPC_TIM3->IR & 4){ // MR2
		// your code	
		LPC_TIM3->IR = 4;				 // clear interrupt flag 
	}
	else if(LPC_TIM3->IR & 8){ // MR3
		// your code	
		LPC_TIM3->IR = 8;				 // clear interrupt flag 
	} 
	
  return;
}




/******************************************************************************
**                            End Of File
******************************************************************************/