// Where is the led connected?
// Port: A
// Pin: 5

#define PERIPH_BASE 			(0X40000000UL)
#define AHB1PERIPH_OFFSET		(0X00020000UL)
#define AHB1PERIPH_BASE			(PERIPH_BASE + AHB1PERIPH_OFFSET)
#define GPIOA_OFFSET			(0X0000UL)

#define GPIOA_BASE				(AHB1PERIPH_BASE + GPIOA_OFFSET)

#define RCC_OFFSET				(0X3800UL)
#define RCC_BASE				(AHB1PERIPH_BASE + RCC_OFFSET)

#define AHB1EN_R_OFFSET			(0x30UL)
#define RCC_AHB1EN_R			(*(volatile unsigned int*)(RCC_BASE + AHB1EN_R_OFFSET))

#define MODE_R_OFFSET			(0x00)
#define GPIOA_MODE_R			(*(volatile unsigned int*)(GPIOA_BASE + MODE_R_OFFSET))

#define OD_R_OFFSET				(0x14UL)
#define GPIOA_OD_R				(*(volatile unsigned int*)(GPIOA_BASE + OD_R_OFFSET))


#define GPIOAEN 				(1U<<0) // 0b 0000 0000 0000 0000 0000 0000 0000 0001

#define	PIN5					(1U<<5)
#define LED_PIN					PIN5


/* The masks we want to build
 * (1U<<10) // Set bit 10 to 1
 * ~(1U<<11) // Set bit 11 to 0
 *
 */

int main(void){
	RCC_AHB1EN_R |= GPIOAEN;

	GPIOA_MODE_R |= (1U<<10);
	GPIOA_MODE_R &=~(1U<<11);

	while(1){
		//EXPERIMENT 1:
		GPIOA_OD_R |= LED_PIN;
	}


return 0;
}
