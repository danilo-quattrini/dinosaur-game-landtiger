/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_adc.c
** Last modified Date:  20184-12-30
** Last Version:        V1.00
** Descriptions:        functions to manage A/D interrupts
** Correlated files:    adc.h
**--------------------------------------------------------------------------------------------------------       
*********************************************************************************************************/

#include "LPC17xx.h"
#include "adc.h"
#include "../led/led.h"
#include "game_func/game.h"
/*----------------------------------------------------------------------------
  A/D IRQ: Executed when A/D Conversion is ready (signal from ADC peripheral)
 *----------------------------------------------------------------------------*/

volatile unsigned short AD_current;   
extern volatile int speed;     /* Last converted value               */
	/**	ADC
	**		
	** In order to increase the speed game it's 
	** necessary to call the ADC interrupt handler
	** every tick of the game in order
	** to see if there's any change from the Potentiometer
	** the voltage of the potentiometer it's 3.3V and the 
	** bit for the conversion are 12.
	**
	** So in order to change the game speed we need to consider
	** 2^12 = 4096 possible combination (Quantum), where 4096 it's 3.3v
	** wherease each step of the potentiometer it's
	** 3.3V / 4096 = 0,000805V
	**
	** In order to work with that we need to  divide the 3.3V at least in 
	** 3 different range, that these range will be our different type of speed.
	** where for instance from 0,000805V to 1,1V it's speed = 1 and will decrease
	** the tick count from 50ms to 35ms.
	*/
void ADC_IRQHandler(void) {
  AD_current = ((LPC_ADC->ADGDR>>4) & 0xFFF);	/* Read Conversion Result             */
  if(AD_current > 0 && AD_current < 1365) {
		speed = 1;
	} else if(AD_current > 1366 && AD_current < 2730){
		speed = 2;
	}else if(AD_current > 2731 && AD_current < 4095){
		speed = 3;
	}
}
