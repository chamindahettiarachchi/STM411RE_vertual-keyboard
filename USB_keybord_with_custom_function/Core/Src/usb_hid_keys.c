/*
 * usb_hid_keys.c
 *
 *  Created on: Mar 29, 2026
 *      Author: chami
 */
#include "stm32f4xx.h"
#include "main.h"
#include <ctype.h>
#include "usb_device.h"
#include "usbd_hid.h"
#include "usb_hid_keys.h"
#include <string.h>
extern USBD_HandleTypeDef hUsbDeviceFS;

//GPIO_PinState lastButtonState = GPIO_PIN_SET;
uint8_t keyReport[8] = {0};



void macro_for_block(void)
{
    send_key(KEY_F);              // f
    send_key(KEY_O);              // o
    send_key(KEY_R);              // r
    send_key_mod(0x02, 0x26);    // (
    send_key(0x33);              // ;
    send_key(0x33);              // ;
    send_key_mod(0x02, 0x27);    // )

    send_key(0x28);              // Enter
    send_key_mod(0x02, 0x2F);    // {
    send_key(0x28);              // Enter
    send_key(0x28);              // Enter
    send_key_mod(0x02, 0x30);    // }
    send_key(0x52);              // Up Arrow
    send_key(0x2B);              // Tab



}

void macro_while_block(void)
{
  send_key(0x1A);              // w
  send_key(0x0B);              // h
  send_key(0x0C);              // i
  send_key(0x0F);              // l
  send_key(0x08);              // e
  send_key_mod(0x02, 0x26);    // (
  send_key_mod(0x02, 0x27);    // )
  send_key(0x28);              // Enter
  send_key_mod(0x02, 0x2F);    // {
  send_key(0x28);              // Enter
  send_key(0x28);              // Enter
  send_key_mod(0x02, 0x30);    // }
  send_key(0x52);              // Up Arrow
  send_key(0x2B);              // Tab  //              // Tab


}

void macro_if_block(void)
{
	  send_key(0x0C);              // i
	  send_key(0x09);              // f
	  send_key_mod(0x02, 0x26);    // (
	  send_key_mod(0x02, 0x27);    // )
	  send_key(0x28);              // Enter
	  send_key_mod(0x02, 0x2F);    // {
	  send_key(0x28);              // Enter
	  send_key(0x28);              // Enter
	  send_key_mod(0x02, 0x30);    // }
	  send_key(0x52);              // Up Arrow
	  send_key(0x2B);
}
void macro_else_block(void)
{
	  send_key(0x08);              // e
	  send_key(0x0F);              // l
	  send_key(0x16);              // s
	  send_key(0x08);              // e
	  send_key(0x28);              // Enter
	  send_key_mod(0x02, 0x2F);    // {
	  send_key(0x28);              // Enter
	  send_key(0x28);              // Enter
	  send_key_mod(0x02, 0x30);    // }
	  send_key(0x52);              // Up Arrow
	  send_key(0x2B);              // Tab
                 // Tab  //              // Tab
}
//void macro_elese_if_block(void)
void macro_else_if_block(void)
{
	   send_key(0x08);              // e
	   send_key(0x0F);              // l
	   send_key(0x16);              // s
	   send_key(0x08);              // e
	   send_key(0x2C);              // Space
	   send_key(0x0C);              // i
	   send_key(0x09);              // f
	   send_key_mod(0x02, 0x26);    // (
	   send_key_mod(0x02, 0x27);    // )
	   send_key(0x28);              // Enter
	   send_key_mod(0x02, 0x2F);    // {
	   send_key(0x28);              // Enter
	   send_key(0x28);              // Enter
	   send_key_mod(0x02, 0x30);    // }
	   send_key(0x52);              // Up Arrow
	   send_key(0x2B);              // Tab
}




void send_key_mod(uint8_t modifier, uint8_t keycode)
{
    keyReport[0] = modifier;
    keyReport[1] = 0x00;
    keyReport[2] = keycode;
    keyReport[3] = 0x00;
    keyReport[4] = 0x00;
    keyReport[5] = 0x00;
    keyReport[6] = 0x00;
    keyReport[7] = 0x00;

    while (USBD_HID_SendReport(&hUsbDeviceFS, keyReport, 8) != USBD_OK)
    {
        HAL_Delay(1);
    }

    HAL_Delay(20);

    keyReport[0] = 0x00;
    keyReport[1] = 0x00;
    keyReport[2] = 0x00;
    keyReport[3] = 0x00;
    keyReport[4] = 0x00;
    keyReport[5] = 0x00;
    keyReport[6] = 0x00;
    keyReport[7] = 0x00;

    while (USBD_HID_SendReport(&hUsbDeviceFS, keyReport, 8) != USBD_OK)
    {
        HAL_Delay(1);
    }

    HAL_Delay(20);
}

void send_key(uint8_t keycode)
{
    keyReport[0] = 0x00;
    keyReport[1] = 0x00;
    keyReport[2] = keycode;
    keyReport[3] = 0x00;
    keyReport[4] = 0x00;
    keyReport[5] = 0x00;
    keyReport[6] = 0x00;
    keyReport[7] = 0x00;

    while (USBD_HID_SendReport(&hUsbDeviceFS, keyReport, 8) != USBD_OK)
    {
        HAL_Delay(1);
    }

    HAL_Delay(20);

    keyReport[0] = 0x00;
    keyReport[1] = 0x00;
    keyReport[2] = 0x00;
    keyReport[3] = 0x00;
    keyReport[4] = 0x00;
    keyReport[5] = 0x00;
    keyReport[6] = 0x00;
    keyReport[7] = 0x00;

    while (USBD_HID_SendReport(&hUsbDeviceFS, keyReport, 8) != USBD_OK)
    {
        HAL_Delay(1);
    }

    HAL_Delay(20);
}

void print_the_word(const char *s)
{
    while (*s != '\0')
    {
        print_char(*s);
        s++;
    }
}



void print_char(char ch)
{
    if (ch >= 'a' && ch <= 'z')
    {
        send_key(KEY_A + (ch - 'a'));
    }
    else if (ch >= 'A' && ch <= 'Z')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_A + (ch - 'A'));
    }
    else if (ch >= '1' && ch <= '9')
    {
        send_key(KEY_1 + (ch - '1'));
    }
    else if (ch == '0')
    {
        send_key(KEY_0);
    }
    else if (ch == ' ')
    {
        send_key(KEY_SPACE);
    }
    else if (ch == '\n')
    {
        send_key(KEY_ENTER);
    }
    else if (ch == ';')
    {
        send_key(KEY_SEMICOLON);
    }
    else if (ch == '(')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_9);
    }
    else if (ch == ')')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_0);
    }
    else if (ch == '{')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_LEFTBRACE);
    }
    else if (ch == '}')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_RIGHTBRACE);
    }
    else if (ch == '=')
    {
        send_key(KEY_EQUAL);
    }
    else if (ch == ',')
    {
        send_key(KEY_COMMA);
    }
    else if (ch == '<')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_COMMA);
    }
    else if (ch == '>')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_DOT);
    }
    else if (ch == '+')
    {
        send_key_mod(KEY_MOD_LSHIFT, KEY_EQUAL);
    }
    else if (ch == '\t')
    {
        send_key(KEY_TAB);
    }
    else if (ch == '-')
    {
        send_key(KEY_MINUS);
    }

}
