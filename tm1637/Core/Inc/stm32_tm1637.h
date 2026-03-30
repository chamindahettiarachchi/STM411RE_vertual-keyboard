/*
 * stm32_tm1637.h
 *
 *  Created on: Dec 20, 2025
 *      Author: chami
 */

#ifndef INC_STM32_TM1637_H_
#define INC_STM32_TM1637_H_
#pragma once

void tm1637Init(void);
void tm1637DisplayDecimal(int v, int displaySeparator);
void tm1637SetBrightness(char brightness);


#endif /* INC_STM32_TM1637_H_ */
