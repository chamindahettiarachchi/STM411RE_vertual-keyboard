/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usb_device.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usbd_hid.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern USBD_HandleTypeDef hUsbDeviceFS;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
GPIO_PinState lastButtonState = GPIO_PIN_SET;
uint8_t keyReport[8] = {0};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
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

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      GPIO_PinState currentButtonState;

      currentButtonState = HAL_GPIO_ReadPin(push_button_GPIO_Port, push_button_Pin);

      if ((lastButtonState == GPIO_PIN_SET) && (currentButtonState == GPIO_PIN_RESET))
      {
          send_key(0x04);   // a
          HAL_Delay(300);
      }

      lastButtonState = currentButtonState;
      HAL_Delay(10);


      if (HAL_GPIO_ReadPin(GPIOA, pushButton_2_Pin) == GPIO_PIN_RESET)
      {
          HAL_Delay(20);  // simple debounce

          if (HAL_GPIO_ReadPin(GPIOA, pushButton_2_Pin) == GPIO_PIN_RESET)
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
        	  send_key(0x2B);              // Tab  //

              while (HAL_GPIO_ReadPin(GPIOA, pushButton_2_Pin) == GPIO_PIN_RESET)
              {
                  HAL_Delay(10);   // wait until button released
              }
          }
      }

      if (HAL_GPIO_ReadPin(GPIOA, pushButton_3_Pin) == GPIO_PIN_RESET)
      {
          HAL_Delay(20);  // debounce

          if (HAL_GPIO_ReadPin(GPIOA, pushButton_3_Pin) == GPIO_PIN_RESET)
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
        	  send_key(0x2B);              // Tab  // 'c'

              while (HAL_GPIO_ReadPin(GPIOA, pushButton_3_Pin) == GPIO_PIN_RESET)
              {
                  HAL_Delay(10);   // wait for release
              }
          }
      }

      if (HAL_GPIO_ReadPin(GPIOA, pushButton_4_Pin) == GPIO_PIN_RESET)
          {
              HAL_Delay(20);  // debounce

              if (HAL_GPIO_ReadPin(GPIOA, pushButton_4_Pin) == GPIO_PIN_RESET)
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
                  while (HAL_GPIO_ReadPin(GPIOA, pushButton_4_Pin) == GPIO_PIN_RESET)
                  {
                      HAL_Delay(10);   // wait for release
                  }
              }
          }


      if (HAL_GPIO_ReadPin(GPIOA, pushButton_5_Pin) == GPIO_PIN_RESET)
               {
                   HAL_Delay(20);  // debounce

                   if (HAL_GPIO_ReadPin(GPIOA, pushButton_5_Pin) == GPIO_PIN_RESET)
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
                 	           // Tab
                       while (HAL_GPIO_ReadPin(GPIOA, pushButton_5_Pin) == GPIO_PIN_RESET)
                       {
                           HAL_Delay(10);   // wait for release
                       }
                   }
               }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 7;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pins : push_button_Pin pushButton_5_Pin pushButton_4_Pin pushButton_3_Pin
                           pushButton_2_Pin */
  GPIO_InitStruct.Pin = push_button_Pin|pushButton_5_Pin|pushButton_4_Pin|pushButton_3_Pin
                          |pushButton_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
