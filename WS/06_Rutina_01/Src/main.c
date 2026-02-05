#include "stm32f4xx.h"
#include "stm32f401xe.h"
#include <stdint.h>

#define GPIOAEN		(1U<<0)
#define PIN5		(1U<<5)
#define	LED_PIN		PIN5

/* TODO: set all bits from PORTA as outputs
 * Modify GPIOA->MODER
 * | 31 | 30 | 29 | 28 | 29 | 28 | 27 | 26 | 25 | 24 | 23 | 22 | 21 | 20 |
 * GPIOA->MODER = 0b010101010101010101010101010101
 */

void delay();

int main(void)
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER = 0b010101010101010101010101010101;

	GPIOA->ODR = 0;

	while(1){
		GPIOA->ODR = 0b00000000000000000000000000000000; // 0
		delay();
		for(int i = 0; i <= 15; i++){
			GPIOA->ODR = (1U<<i);
			delay();
		}

	}
}

void delay(){
	for(int i=0; i<1000000;i++){}
}
