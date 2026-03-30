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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "st7567.h"
#include <string.h>
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
    MODE_NORMAL,
    MODE_EDIT
} SystemMode_t;

typedef enum
{
    FIELD_HOUR,
    FIELD_MIN,
    FIELD_DATE,
    FIELD_MONTH,
    FIELD_YEAR,
    FIELD_MAX
} RTC_Field_t;


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
RTC_HandleTypeDef hrtc;

/* USER CODE BEGIN PV */
SystemMode_t sysMode = MODE_NORMAL;
RTC_Field_t  editField = FIELD_HOUR;

RTC_TimeTypeDef editTime;
RTC_DateTypeDef editDate;

RTC_TimeTypeDef gTime;
RTC_DateTypeDef gDate;

uint32_t blinkPrev = 0;
uint8_t blinkState = 1;   // 1 = visible, 0 = hidden

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */



uint8_t ButtonPressed(GPIO_TypeDef *port, uint16_t pin)
{
    static uint32_t lastTime[16] = {0};
    uint8_t index = __builtin_ctz(pin);   // get pin index

    if(!HAL_GPIO_ReadPin(port, pin))
    {
        if(HAL_GetTick() - lastTime[index] > 200)
        {
            lastTime[index] = HAL_GetTick();
            return 1;
        }
    }
    return 0;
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
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  lcd_init();
  lcd_clear();
 // lcd_string(0, 0,"test");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(HAL_GetTick() - blinkPrev >= 500)
	  {
	      blinkState ^= 1;   // toggle
	      blinkPrev = HAL_GetTick();
	  }

	  if(ButtonPressed(GPIOA, GPIO_PIN_9))  // MIDDLE
	  {
	      if(sysMode == MODE_NORMAL)
	      {
	          HAL_RTC_GetTime(&hrtc, &editTime, RTC_FORMAT_BIN);
	          HAL_RTC_GetDate(&hrtc, &editDate, RTC_FORMAT_BIN);

	          sysMode = MODE_EDIT;
	          editField = FIELD_HOUR;
	      }
	      else
	      {
	          HAL_RTC_SetTime(&hrtc, &editTime, RTC_FORMAT_BIN);
	          HAL_RTC_SetDate(&hrtc, &editDate, RTC_FORMAT_BIN);

	          sysMode = MODE_NORMAL;
	      }
	  }

	  if(sysMode == MODE_EDIT)
	  {
	      if(ButtonPressed(GPIOA, GPIO_PIN_10))   // RIGHT
	      {
	          editField++;
	          if(editField >= FIELD_MAX)
	              editField = 0;
	      }

	      if(ButtonPressed(GPIOA, GPIO_PIN_7))    // LEFT
	      {
	          if(editField == 0)
	              editField = FIELD_MAX - 1;
	          else
	              editField--;
	      }
	  }
	  if(sysMode == MODE_EDIT)
	  {
	      if(ButtonPressed(GPIOA, GPIO_PIN_8))   // UP
	      {
	          switch(editField)
	          {
	              case FIELD_HOUR:
	                  editTime.Hours = (editTime.Hours + 1) % 24;
	                  break;

	              case FIELD_MIN:
	                  editTime.Minutes = (editTime.Minutes + 1) % 60;
	                  break;

	              case FIELD_DATE:
	                  editDate.Date = (editDate.Date % 31) + 1;
	                  break;

	              case FIELD_MONTH:
	                  editDate.Month = (editDate.Month % 12) + 1;
	                  break;

	              case FIELD_YEAR:
	                  editDate.Year = (editDate.Year + 1) % 100;
	                  break;
	          }
	      }

	      if(ButtonPressed(GPIOA, GPIO_PIN_11))   // DOWN
	      {
	          switch(editField)
	          {
	              case FIELD_HOUR:
	                  editTime.Hours = (editTime.Hours == 0) ? 23 : editTime.Hours - 1;
	                  break;

	              case FIELD_MIN:
	                  editTime.Minutes = (editTime.Minutes == 0) ? 59 : editTime.Minutes - 1;
	                  break;

	              case FIELD_DATE:
	                  editDate.Date = (editDate.Date == 1) ? 31 : editDate.Date - 1;
	                  break;

	              case FIELD_MONTH:
	                  editDate.Month = (editDate.Month == 1) ? 12 : editDate.Month - 1;
	                  break;

	              case FIELD_YEAR:
	                  editDate.Year = (editDate.Year == 0) ? 99 : editDate.Year - 1;
	                  break;
	          }
	      }
	  }

	  if(sysMode == MODE_NORMAL)
	  {
	      HAL_RTC_GetTime(&hrtc, &gTime, RTC_FORMAT_BIN);
	      HAL_RTC_GetDate(&hrtc, &gDate, RTC_FORMAT_BIN);
	  }





	  char line1[20];
	  char line2[20];

	  uint8_t h, m, s;
	  uint8_t d, mo, y;

	  if(sysMode == MODE_NORMAL)
	  {
	      h  = gTime.Hours;
	      m  = gTime.Minutes;
	      s  = gTime.Seconds;
	      d  = gDate.Date;
	      mo = gDate.Month;
	      y  = gDate.Year;
	  }
	  else
	  {
	      h  = editTime.Hours;
	      m  = editTime.Minutes;
	      s  = editTime.Seconds;
	      d  = editDate.Date;
	      mo = editDate.Month;
	      y  = editDate.Year;
	  }

	  /* ---------- TIME LINE ---------- */
	  if(sysMode == MODE_EDIT && blinkState == 0)
	  {
	      switch(editField)
	      {
	          case FIELD_HOUR:
	              sprintf(line1, "  :%02d:%02d", m, s);
	              break;

	          case FIELD_MIN:
	              sprintf(line1, "%02d:  :%02d", h, s);
	              break;

	          default:
	              sprintf(line1, "%02d:%02d:%02d", h, m, s);
	              break;
	      }
	  }
	  else
	  {
	      sprintf(line1, "%02d:%02d:%02d", h, m, s);
	  }

	  /* ---------- DATE LINE ---------- */
	  if(sysMode == MODE_EDIT && blinkState == 0)
	  {
	      switch(editField)
	      {
	          case FIELD_DATE:
	              sprintf(line2, "  /%02d/20%02d", mo, y);
	              break;

	          case FIELD_MONTH:
	              sprintf(line2, "%02d/  /20%02d", d, y);
	              break;

	          case FIELD_YEAR:
	              sprintf(line2, "%02d/%02d/20  ", d, mo);
	              break;

	          default:
	              sprintf(line2, "%02d/%02d/20%02d", d, mo, y);
	              break;
	      }
	  }
	  else
	  {
	      sprintf(line2, "%02d/%02d/20%02d", d, mo, y);
	  }

	  lcd_string(0, 0, line1);
	  lcd_string(0, 2, line2);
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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutRemap = RTC_OUTPUT_REMAP_NONE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  hrtc.Init.OutPutPullUp = RTC_OUTPUT_PULLUP_NONE;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */

  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
  sTime.Hours = 0x0;
  sTime.Minutes = 0x0;
  sTime.Seconds = 0x0;
  sTime.SubSeconds = 0x0;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
//  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
//  {
//    Error_Handler();
//  }
  sDate.WeekDay = RTC_WEEKDAY_TUESDAY;
  sDate.Month = RTC_MONTH_JANUARY;
  sDate.Date = 0x1;
  sDate.Year = 0x26;

//  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK)
//  {
//    Error_Handler();
//  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA7 PA8 PA9
                           PA10 PA11 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9
                          |GPIO_PIN_10|GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA1 */
  GPIO_InitStruct.Pin = GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 PB2 PB3
                           PB4 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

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
