/*
 * led.h
 *
 *  Created on: Aug 23, 2026
 *      Author: efe
 */

#ifndef MODULES_LED_H_
#define MODULES_LED_H_

void led_init(void);
void DMA_init(void);

void GPIO_Config(void);
void ADC_Config(void);
uint16_t Read_ADC();

#endif /* MODULES_LED_H_ */
