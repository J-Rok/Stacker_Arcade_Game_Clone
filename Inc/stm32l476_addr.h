/*
 * stm32l476_addr.h
 *
 *  Created on: Oct 22, 2026
 *      Author: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#include <stdint.h>

#ifndef STM32L476_ADDR_H_
#define STM32L476_ADDR_H_

// Define RCC registers and bit masks
#define RCC_BASE					(uint32_t) 0x40021000UL

typedef struct {
	volatile uint32_t CR;
	volatile uint32_t UNUSED0[2]; // Unused registers
	volatile uint32_t PLLCFGR;
	volatile uint32_t PLLSAI1CFGR;
	volatile uint32_t UNUSED1[14];
	volatile uint32_t AHB2ENR;
	volatile uint32_t UNUSED2[2];
	volatile uint32_t APB1ENR1;
	volatile uint32_t UNUSED3; 	   // Unused registers
	volatile uint32_t APB2ENR;
	volatile uint32_t UNUSED4[9];
	volatile uint32_t CCIPR;
}RCC_TYPE;

#define RCC 						((RCC_TYPE*) RCC_BASE)

#define RCC_CR_HSIRDY				(uint32_t)(0b1U << 10)
#define RCC_CR_HSION				(uint32_t)(0b1UL << 8)
#define RCC_CR_PLLSAI1ON			(uint32_t)(0b1UL << 26)
#define RCC_CR_PLLSAI1RDY			(uint32_t)(0b1UL << 27)

#define RCC_PLLCFGR_PLLSRC_MSI		(uint32_t)(0b01UL << 0)
#define RCC_PLLCFGR_PLLM8			(uint32_t)(0b111UL << 4)

#define RCC_PLLSAI1CFGR_PLLSAI1N8	(uint32_t)(0b0001000UL << 8)
#define RCC_PLLSAI1CFGR_PLLSAI1R8	(uint32_t)(0b11UL << 25)
#define RCC_PLLSAI1CFGR_PLLSAI1EN	(uint32_t)(0b1UL << 24)

#define RCC_APB1ENR1_I2C1EN			(uint32_t)(0b1UL << 21)			// I2C1 enable mask

#define RCC_AHB2ENR_GPIOAEN			(uint32_t)(0b1U << 0) 			// GPIOA enable mask
#define RCC_AHB2ENR_GPIOBEN			(uint32_t)(0b1U << 1) 			// GPIOB enable mask
#define RCC_AHB2ENR_ADCEN			(uint32_t)(0b1UL << 13)


#define RCC_APB2ENR_SPI1EN			(uint32_t)(0b1UL << 12) 		// SPI1 enable mask
#define RCC_APB2ENR_SYSCFGEN		(uint32_t)(0b1 << 0) 			// SYSCFG enable mask

#define RCC_CCPIR_ADCSEL_PLLSAI1	(uint32_t)(0b01UL << 28)
#define RCC_CCIPR_I2C1SEL_HSI16		(uint32_t)(0b10 << 12)

// Defines GPIO registers and bit masks
#define GPIOA_BASE 					(uint32_t) 0x48000000UL
#define GPIOB_BASE					(uint32_t) 0x48000400UL

typedef struct {
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFRL;
	volatile uint32_t AFRH;
	volatile uint32_t BRR;
	volatile uint32_t ASCR;
}GPIO_TYPE;

#define GPIOA						((GPIO_TYPE*) GPIOA_BASE)
#define GPIOB						((GPIO_TYPE*) GPIOB_BASE)

#define GPIO_MODER_IN_0				(uint32_t)(0b00U << 0)

#define GPIO_MODER_OUT_1			(uint32_t)(0b01U << (1*2))
#define GPIO_MODER_OUT_4			(uint32_t)(0b01U << (4*2))
#define GPIO_MODER_OUT_6 			(uint32_t)(0b01U << (6*2))
#define GPIO_MODER_OUT_14			(uint32_t)(0b01U << (14*2))
#define GPIO_MODER_OUT_15			(uint32_t)(0b01U << (15*2))

#define GPIO_MODER_AF_5 			(uint32_t)(0b10U << (5*2))
#define GPIO_MODER_AF_7 			(uint32_t)(0b10U << (7*2))
#define GPIO_MODER_AF_8				(uint32_t)(0b10U << (8*2))
#define GPIO_MODER_AF_9				(uint32_t)(0b10U << (9*2))

#define GPIO_MODER_ANALOG_1			(uint32_t)(0b11U << (1*2))

#define GPIO_OTYPER_OD_8			(uint32_t)(0b1U << 8)
#define GPIO_OTYPER_OD_9			(uint32_t)(0b1U << 9)

#define GPIO_PUPDR_UP_8				(uint32_t)(0b01UL << (8*2))
#define GPIO_PUPDR_UP_9				(uint32_t)(0b01UL << (9*2))

#define GPIO_IDR_0					(uint32_t)(0b1U << 0)

#define GPIO_ODR_4					(uint32_t)(0b1U << 4)
#define GPIO_ODR_6					(uint32_t)(0b1U << 6)
#define GPIO_ODR_14					(uint32_t)(0b1U << 14)
#define GPIO_ODR_15					(uint32_t)(0b1 << 15)

#define GPIO_AFRL_AF5_5	 			(uint32_t)(0b0101UL << (5*4))
#define GPIO_AFRL_AF5_7 	 		(uint32_t)(0b0101UL << (7*4))

#define GPIO_AFRH_AF4_8				(uint32_t)(0b0100 << 0)
#define GPIO_AFRH_AF4_9				(uint32_t)(0b0100 << (4*1))

#define GPIO_ASCR_ASCR1				(uint32_t)(0b1 << 1)

// Defines SPI registers and bit masks
#define SPI1_BASE					(uint32_t) 0x40013000UL

typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SR;
	volatile uint16_t DR;
}SPI_TYPE;

#define SPI1 						((SPI_TYPE*) SPI1_BASE)

#define SPI_CR1_BR					(uint32_t)(0b001U << 3)
#define SPI_CR1_SPE					(uint32_t)(0b1U << 6)
#define SPI_CR1_MSTR				(uint32_t)(0b1U << 2)
#define SPI_CR1_SSM					(uint32_t)(0b1U << 9)
#define SPI_CR1_SSI					(uint32_t)(0b1U << 8)

#define SPI_CR2_DS					(uint32_t)(0b1111U << 8)

#define SPI_SR_TXE					(uint32_t)(0b1U << 1)
#define SPI_SR_BSY					(uint32_t)(0b1U << 7)


// Defines I2C registers and bit masks
#define I2C1_BASE					(uint32_t) 0x40005400UL

typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t UNUSED0[2];
	volatile uint32_t TIMINGR;
	volatile uint32_t UNUSED1;
	volatile uint32_t ISR;
	volatile uint32_t ICR;
	volatile uint32_t UNUSED2[2];
	volatile uint32_t TXDR;
}I2C_TYPE;

#define I2C1						((I2C_TYPE*) I2C1_BASE)

#define I2C_CR1_PE					(uint32_t)(0b1U << 0)

#define I2C_CR2_START				(uint32_t)(0b1 << 13)
#define I2C_CR2_AUTOEND				(uint32_t)(0b1 << 25)
#define I2C_CR2_NBYTES_POS			(uint8_t) 16

#define I2C_ISR_TXIS				(uint32_t)(0b1 << 1)
#define I2C_ISR_NACKF				(uint32_t)(0b1 << 4)
#define I2C_ISR_STOPF				(uint32_t)(0b1 << 5)

#define I2C_ICR_NACKCF				(uint32_t)(0b1 << 4)
#define I2C_ICR_STOPCF				(uint32_t)(0b1 << 5)

// Defines SYSCFG registers and bit masks
#define SYSCFG_BASE					(uint32_t) 0x40010000UL

typedef struct {
	volatile uint32_t UNUSED0[2];
	volatile uint32_t EXTICR1;
}SYSCFG_TYPE;

#define SYSCFG						((SYSCFG_TYPE*) SYSCFG_BASE)

#define SYSCFG_EXTICR1_PA0			(uint32_t)(0b0000 << 0)

// Define NVIC registers and bit masks
#define NVIC_BASE					(uint32_t) 0xE000E100UL

typedef struct {
	volatile uint32_t ISER0;
}NVIC_TYPE;

#define NVIC						((NVIC_TYPE*) NVIC_BASE)

#define NVIC_ISER0_EXTI0			(uint32_t)(0b1 << 6)

// Defines EXTI registers and bit masks
#define EXTI_BASE					(uint32_t) 0x40010400UL

typedef struct {
	volatile uint32_t IMR1;
	volatile uint32_t UNUSED0;
	volatile uint32_t RTSR1;
	volatile uint32_t UNUSED1[2];
	volatile uint32_t PR1;
}EXTI_TYPE;

#define EXTI						((EXTI_TYPE*) EXTI_BASE)

#define EXTI_IMR1_0					(uint32_t)(0b1 << 0)

#define EXTI_RTSR1_0				(uint32_t)(0b1 << 0)

#define EXTI_PR1_0					(uint32_t)(0b1 << 0)

// Defines SYSTICK registers and bit masks
#define SYSTICK_BASE				(uint32_t)(0xE000E010)

typedef struct {
volatile uint32_t CTRL;
volatile uint32_t LOAD;
volatile uint32_t VAL;
}SYSTICK_TYPE;

#define SYSTICK						((SYSTICK_TYPE*) SYSTICK_BASE)

#define SYSTICK_CTRL_CLKSOURCE		(uint32_t)(0b1 << 2)
#define SYSTICK_CTRL_TICKINT		(uint32_t)(0b1 << 1)
#define SYSTICK_CTRL_ENABLE			(uint32_t)(0b1 << 0)

// Defines ADC registers and bit masks
#define ADC1_BASE					(uint32_t)(0x50040000)

typedef struct {
	volatile uint32_t ISR;
	volatile uint32_t IER;
	volatile uint32_t CR;
	volatile uint32_t CFGR;
	volatile uint32_t UNUSED0;
	volatile uint32_t SMPR1;
	volatile uint32_t UNUSED1[6];
	volatile uint32_t SQR1;
	volatile uint32_t UNUSED2[3];
	volatile uint32_t DR;
}ADC_TYPE;

#define ADC1						((ADC_TYPE*) ADC1_BASE)

// ADC common control register
#define ADC_COMMON_CCR				(*(volatile uint32_t*) 0x50040308UL)
#define ADC_CCR_CKMODE_HCLK_ASYNCH	(uint32_t)(0b00UL << 16)
#define ADC_CCR_PRESC_ADCCLK_DIV256	(uint32_t)(0b1011UL << 18)

#define ADC_SQR1_L_MASK				(uint32_t)(0b1111UL << 0)
#define ADC_SQR1_SQ1_MASK			(uint32_t)(0b11111UL << 6)
#define ADC_SQR1_SQ1_CH6			(uint32_t)(6UL << 6)	// PA1 = ADC1_IN6

#define ADC_CFGR_RES_MASK			(uint32_t)(0b11 << 3)
#define ADC_SMPR1_SMP6_MASK			(uint32_t)(0b111 << (6*3))

#define ADC_ISR_ADRDY				(uint32_t)(0b1 << 0)
#define ADC_ISR_EOC					(uint32_t)(0b1 << 2)

#define ADC_IER_ADRDYIE				(uint32_t)(0b1 << 0)

#define ADC_CR_ADCEN				(uint32_t)(0b1 << 0)
#define ADC_CR_ADSTART				(uint32_t)(0b1 << 2)
#define ADC_CR_ADVREGEN				(uint32_t)(0b1 << 28)
#define ADC_CR_DEEPPWD				(uint32_t)(0b1UL << 29)
#define ADC_CR_ADCCAL				(uint32_t)(0b1UL << 31)

#define ADC_CFGR_RES_8_BIT			(uint32_t)(0b10 << 3)

#define ADC_SMPR1_SMP6				(uint32_t)(0b111 << (6*3))	// 640.5 ADC cycles (max sampling time)

// Defines register and bit mask to enable FPU
#define CAPCR						(*(volatile uint32_t*) 0xE000ED88)

#define FPUEN						(uint32_t)(0b1111UL << 20);

#endif /* STM32L476_ADDR_H_ */
