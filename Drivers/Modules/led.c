/*
 * led.c
 *
 *  Created on: Aug 23, 2026
 *      Author: efe
 */

#include "stm32f4xx_hal.h"

void led_init(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;


	GPIOD->MODER |= (1 << 30);
	GPIOD->MODER &= ~(1 << 31);

	GPIOD->OTYPER &= ~(1 << 15);

	GPIOD->OSPEEDR &= ~(1 << 30);
	GPIOD->OSPEEDR &= ~(1 << 31);

	GPIOD->PUPDR &= ~(1 << 30);
	GPIOD->PUPDR &= ~(1 << 31);


}

extern uint32_t memory1_data;
extern uint32_t memory2_data;

extern uint32_t *memory1_p;
extern uint32_t *memory2_p;

extern uint32_t *repeat_pointer;
extern uint32_t repeat;


void DMA_init(void) {

	memory1_data=1000;
	memory2_data=500;

	memory1_p=&memory1_data;
	memory2_p=&memory2_data;

	repeat_pointer=&repeat;


	RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;

	DMA2_Stream7->CR |= DMA_SxCR_CHSEL_0;
	DMA2_Stream7->CR |= DMA_SxCR_CHSEL_1;
	DMA2_Stream7->CR |= DMA_SxCR_CHSEL_2;

	DMA2_Stream7->CR &= ~(DMA_SxCR_MSIZE_0);
	DMA2_Stream7->CR |= DMA_SxCR_MSIZE_1;

	DMA2_Stream7->CR &= ~(DMA_SxCR_PSIZE_0);
	DMA2_Stream7->CR |= DMA_SxCR_PSIZE_1;

	DMA2_Stream7->CR &= ~(DMA_SxCR_DIR_0);
	DMA2_Stream7->CR |= DMA_SxCR_DIR_1;

	DMA2_Stream7->NDTR = 1;

	DMA2_Stream7->PAR = (uint32_t) repeat_pointer;
	DMA2_Stream7->M0AR = (uint32_t) memory2_p;

	//DMA2_Stream7->CR |= DMA_SxCR_EN;

}





void ADC_Config(void) {

	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

	//00: 12-bit (15 ADCCLK cycles)

	//ADC1->CR1 &= ~(ADC_CR1_RES_0);
	//ADC1->CR1 &= ~(ADC_CR1_RES_1);

	// 11: 6-bit (9 ADCCLK cycles)

	ADC1->CR1 |= ADC_CR1_RES_0;
	ADC1->CR1 |= ADC_CR1_RES_1;

	ADC1->CR2 |= ADC_CR2_ADON;

	ADC1->SMPR2 &= ADC_SMPR2_SMP0_0;
	ADC1->SMPR2 &= ADC_SMPR2_SMP0_1;
	ADC1->SMPR2 |= ADC_SMPR2_SMP0_2;

	ADC->CCR &= ADC_CCR_ADCPRE_0;
	ADC->CCR &= ADC_CCR_ADCPRE_1;

}

void GPIO_Config(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	// A0 USER BUTTON

	GPIOA->MODER |= (1 << 0);
	GPIOA->MODER |= (1 << 1);

	GPIOA->OSPEEDR |=(1<<0);
	GPIOA->OSPEEDR |=(1<<1);


}


uint16_t Read_ADC(){

uint16_t value;

//ADC1->CR2 |= 0x40000000; // SWSTART(30.bit) Enable
ADC1->CR2 |= ADC_CR2_SWSTART;

while(!(ADC1->SR & 0x00000002));


// EOC Bayrağı kalkana kadar bekler
	// {
	// GPIOD->BSRR |=GPIO_BSRR_BS15;
	// }

value = ADC1->DR; // Data Registerındaki bilgiyi al ve değişkene ata
if(ADC1->SR & ADC_SR_STRT){
	GPIOD->BSRR |=GPIO_BSRR_BS15;
}

return value;
}

