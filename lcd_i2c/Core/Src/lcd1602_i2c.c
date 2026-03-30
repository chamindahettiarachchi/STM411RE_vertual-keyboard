
#include "lcd1602_i2c.h"

/* LCD control bits */
#define LCD_EN  0x04
#define LCD_RW  0x02
#define LCD_RS  0x01
#define LCD_BL  0x08   // Backlight ON

static I2C_HandleTypeDef *lcd_i2c;

/* Low-level write */
static void LCD_Write(uint8_t data)
{
    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, &data, 1, HAL_MAX_DELAY);
}

/* Pulse enable */
static void LCD_Enable(uint8_t data)
{
    LCD_Write(data | LCD_EN);
    HAL_Delay(1);
    LCD_Write(data & ~LCD_EN);
    HAL_Delay(1);
}

/* Send 4-bit */
static void LCD_Send4Bits(uint8_t data)
{
    LCD_Write(data);
    LCD_Enable(data);
}

/* Send command */
void LCD_SendCmd(uint8_t cmd)
{
    uint8_t high = (cmd & 0xF0) | LCD_BL;
    uint8_t low  = ((cmd << 4) & 0xF0) | LCD_BL;

    LCD_Send4Bits(high);
    LCD_Send4Bits(low);
}

/* Send data */
void LCD_SendData(uint8_t data)
{
    uint8_t high = (data & 0xF0) | LCD_RS | LCD_BL;
    uint8_t low  = ((data << 4) & 0xF0) | LCD_RS | LCD_BL;

    LCD_Send4Bits(high);
    LCD_Send4Bits(low);
}

/* Initialize LCD */
void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    lcd_i2c = hi2c;

    HAL_Delay(50);

    LCD_Send4Bits(0x30 | LCD_BL);
    HAL_Delay(5);
    LCD_Send4Bits(0x30 | LCD_BL);
    HAL_Delay(1);
    LCD_Send4Bits(0x30 | LCD_BL);
    HAL_Delay(10);

    LCD_Send4Bits(0x20 | LCD_BL);   // 4-bit mode

    LCD_SendCmd(LCD_FUNCTION_SET);
    LCD_SendCmd(LCD_DISPLAY_ON);
    LCD_SendCmd(LCD_CLEAR);
    LCD_SendCmd(LCD_ENTRY_MODE);
}

/* Clear LCD */
void LCD_Clear(void)
{
    LCD_SendCmd(LCD_CLEAR);
    HAL_Delay(2);
}

/* Set cursor */
void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? 0x00 : 0x40;
    LCD_SendCmd(LCD_SET_CURSOR | (addr + col));
}

/* Print string */
void LCD_Print(char *str)
{
    while (*str)
    {
        LCD_SendData(*str++);
    }
}

