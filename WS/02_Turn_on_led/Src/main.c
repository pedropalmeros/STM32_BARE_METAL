// Where is the led connected?
// Port: A
// Pin: 5
#include <stdint.h>

#define PERIPH_BASE 			(0X40000000UL)
#define AHB1PERIPH_OFFSET		(0X00020000UL)
#define AHB1PERIPH_BASE			(PERIPH_BASE + AHB1PERIPH_OFFSET)
#define GPIOA_OFFSET			(0X0000UL)

#define GPIOA_BASE				(AHB1PERIPH_BASE + GPIOA_OFFSET)

#define RCC_OFFSET				(0X3800UL)
#define RCC_BASE				(AHB1PERIPH_BASE + RCC_OFFSET)

#define GPIOAEN 				(1U<<0) // 0b 0000 0000 0000 0000 0000 0000 0000 0001

#define	PIN5					(1U<<5)
#define LED_PIN					PIN5

#define __IO					volatile

/*
typedef struct{
	volatile uint32_t MODER; 	// GPIO port mode register,					Address offset: 0x00
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR; 		// GPIO port output data register,			Address offset: 0x14
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFRL;
	volatile uint32_t AFRLH;
}GPIO_TypeDef;
*/


typedef struct{
	volatile uint32_t MODER; 	// GPIO port mode register,					Address offset: 0x00
	volatile uint32_t DUMMY[4];
	volatile uint32_t ODR; 		// GPIO port output data register,			Address offset: 0x14
}GPIO_TypeDef;




/*
typedef struct{
	__IO uint32_t	CR;				// RCC clock control register					Address offset: 0x00
	__IO uint32_t 	PLLCFGR;		// RCC PLL configuration register				Address offset: 0x04
	__IO uint32_t	CFGR; 			// RCC clock configuration register				Address offset: 0x08
	__IO uint32_t	CIR;			// RCC clock interrupt register					Address offset: 0x0C
	__IO uint32_t	AHB1RSTR;		// RCC AHB1 peripheral reset register			Address offset: 0x10
	__IO uint32_t	AHB2RSTR;		// RCC AHB2 peripheral reset register			Address offset: 0x14
	     uint32_t	RESERVED[2];		// RCC AHB3 peripheral reset register			Address offset: 0x18
	__IO uint32_t 	APB1RSTR;		// RCC APB1 peripheral reset register			Address offset: 0x20
	__IO uint32_t 	APB2RSTR;		// RCC APB2 peripheral reset register			Address offset: 0x24
		 uint32_t	RESERVED1[2];
	__IO uint32_t	AHB1ENR;		// RCC AHB1 peripheral clock register			Address offset: 0x30
	__IO uint32_t	AHB2ENR;		// RCC AHB2 peripheral clock register			Address offset: 0x34
	     uint32_t 	RESERVED;		// RCC AHB3 peripheral clock register			Address offset: 0x38
		 uint32_t	RESERVED2;		// Reserved, 0x3C
	__IO uint32_t	APB1ENR;		// RCC APB1 peripheral clock enable register					Address offset: 0x40
	__IO uint32_t	APB2ENR;		// RCC APB2 peripheral clock enable register					Address offset: 0x44
	__IO uint32_t	RESERVED[2];
	__IO uint32_t	AHB1LPENR;		// RCC AHB1 peripheral clock enable in low power mode register	Address offset: 0x50
	__IO uint32_t	AHB2LPENR; 		// RCC AHB2 peripheral clock enable in low power mode register	Address offset: 0x54
	     uint32_t	RESERVED[2];
	__IO uint32_t 	APB1LPENR;		// RCC APB1 peripheral clock enable in low power mode register	Address offset: 0x60
	__IO uint32_t	APB2LPENR;		// RCC APB2 Peripheral clock enable in low power mode register 	Address offset: 0x56;
	     uint32_t	RESERVED5[2];
	__IO uint32_t	BDCR;			// RCC Backup domain control register							Address offset: 0x70
	__IO uint32_t	CSR;			// RCC Clock Control & status register							Address offset: 0x74
		 uint32_t	RESERVED6[2];
	__IO uint32_t 	SSCGR;			// RCC spread spectrum clock generation register				Address offset: 0x80
	__IO uint32_t	PLLI2SCFGR;		// RCC PLLI2S Configuration register							Address offset: 0x84
		 uint32_t 	RESERVED7[1];	// Reserved, 0x88
	__IO uint32_t	DCKCFGR; 		// RCC Dedicated Clocks configuration register					Address offset: 0x8C
} RCC_TypeDef;
*/

typedef struct{
	volatile uint32_t 	DUMMY[12]; 		// Reserved, 0x28-0x2c
	volatile uint32_t	AHB1ENR;	// RCC AHB1 peripheral clock register
} RCC_TypeDef;

#define RCC 	((RCC_TypeDef*) RCC_BASE)
#define GPIOA	((GPIO_TypeDef*) GPIOA_BASE)


/* The masks we want to build
 * (1U<<10) // Set bit 10 to 1
 * ~(1U<<11) // Set bit 11 to 0
 *
 */

int main(void){
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &=~ (1U<<11);

	while(1){
		GPIOA->ODR ^= LED_PIN;

		for(int i=0; i<1000000;i++){}
	}


return 0;
}
