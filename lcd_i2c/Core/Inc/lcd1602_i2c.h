#ifndef __LCD1602_I2C_H
#define __LCD1602_I2C_H

#include "stm32f0xx_hal.h"

/* Change if needed */
#define LCD_I2C_ADDR  (0x27 << 1)   // 0x27 or 0x3F

/* LCD commands */
#define LCD_CLEAR           0x01
#define LCD_HOME            0x02
#define LCD_ENTRY_MODE      0x06
#define LCD_DISPLAY_ON      0x0C
#define LCD_FUNCTION_SET    0x28
#define LCD_SET_CURSOR      0x80

void LCD_Init(I2C_HandleTypeDef *hi2c);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(char *str);
void LCD_SendCmd(uint8_t cmd);
void LCD_SendData(uint8_t data);

#endif







