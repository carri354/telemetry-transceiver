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
#include "dma.h"
#include "rtc.h"
#include "spi.h"
#include "subghz.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "evclib.h"
#include "gps.h"
#include "lora.h"
#include "mcp2515.h"
#include "GNSS.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t message[8] = "Hello!!";

extern GNSS_StateHandle GNSS_Handle;

uint8_t outbuf[8] = "whatttt\0";
uint8_t size;

uint8_t rxb0[13];
uint8_t rxb1[13];

uint8_t rx0Data[8];
uint8_t rx1Data[8];

//GPS_Handle_t gps;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
volatile uint8_t canIrqPending = 0;

/* GPIO Interrupt Handler */
void HAL_GPIO_EXTI_Callback(uint16_t gpio_pin) {
	// if (gpio_pin == GPIO_PIN_0) {
	HAL_GPIO_WritePin(DBG_LED_1_GPIO_Port, DBG_LED_1_Pin, GPIO_PIN_RESET);
	canIrqPending = 1;
	// }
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
  MX_DMA_Init();
  MX_SUBGHZ_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_RTC_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
	HAL_GPIO_WritePin(GPS_RESET_N_GPIO_Port, GPS_RESET_N_Pin, GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(GPS_RESET_N_GPIO_Port, GPS_RESET_N_Pin, GPIO_PIN_SET);
	HAL_Delay(20);

	// NOTE: THE LEDs are active low
	HAL_GPIO_WritePin(DBG_LED_1_GPIO_Port, DBG_LED_1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(DBG_LED_2_GPIO_Port, DBG_LED_2_Pin, GPIO_PIN_SET);


	DBG_Init(&huart2);

//	MCP_Status_t status = MCP_Init();
//	DBG(DBG_W, DBG_MAIN, "MCP Init Status: %d", status);


//	lora_init(LORA_SF7, LORA_BW_500);
//	lora_setupTX();

//	gps_init(&gps, &huart1);


//		lora_init(LORA_SF7, LORA_BW_500);
//		lora_setupRX();
//		lora_startContinuousRx((uint32_t)0xFFFFFF);

	GNSS_Init(&GNSS_Handle, &huart1);
		HAL_Delay(1000);
		GNSS_LoadConfig(&GNSS_Handle);
		uint32_t Timer = HAL_GetTick();


	DBG(DBG_MAIN,DBG_I, "Scout Online");
	int count = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
	{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */



				uint8_t msgCount = 0;
				if (canIrqPending) {
					DBG(DBG_MAIN, DBG_I, "CAN Message Received!");
					HAL_GPIO_WritePin(DBG_LED_1_GPIO_Port, DBG_LED_1_Pin, GPIO_PIN_SET);
					MCP_ReadRxBuffer(rxb0, rxb1, &msgCount);

					memcpy(rx0Data, rxb0 + 5, 8);
					memcpy(rx1Data, rxb1 + 5, 1);

					DBG(DBG_MAIN, DBG_I, "Accel Value: %d", rx0Data[0]);
					DBG(DBG_MAIN, DBG_I, "Brake Value: %d", rx1Data[0]);
					canIrqPending = 0;


					DBG(DBG_MAIN, DBG_I,"Sending LoRa Message");
					lora_send(rx0Data, LORA_TIMEOUT);
				}



//				uint8_t msgCount = 0;
//								if (canIrqPending) {
//									DBG(DBG_MAIN, DBG_I, "CAN Message Received!");
//									HAL_GPIO_WritePin(DBG_LED_1_GPIO_Port, DBG_LED_1_Pin, GPIO_PIN_SET);
//									MCP_ReadRxBuffer(rxb0, rxb1, &msgCount);
//
//									memcpy(rx0Data, rxb0 + 5, 1);
//									memcpy(rx1Data, rxb1 + 5, 1);
//
//									DBG(DBG_MAIN, DBG_I, "Pedal Value: %d", rx0Data[0]);
//									canIrqPending = 0;
//
//
//									DBG(DBG_MAIN, DBG_I,"Sending LoRa Message");
//									lora_send(rx0Data, LORA_TIMEOUT);
//								}



//		HAL_Delay(10);


//				int status = lora_receive(outbuf, &size, 8);
//				if(status == 0){
//					DBG(DBG_MAIN,DBG_I,"Received message of size: %d\n", size);
//					DBG(DBG_MAIN,DBG_I,"Message: %s", outbuf);
//				}else{
//					DBG(DBG_MAIN, DBG_E, "Status: %d", status);
//				}
//
//				HAL_Delay(100);



				if ((HAL_GetTick() - Timer) > 1000) {
							DBG(DBG_MAIN,DBG_W,"\ncount: %d", count);
							count++;
							GNSS_GetUniqID(&GNSS_Handle);
							GNSS_ParseBuffer(&GNSS_Handle);
							GNSS_GetVer(&GNSS_Handle);
							GNSS_ParseBuffer(&GNSS_Handle);
							HAL_Delay(250);
							GNSS_GetPVTData(&GNSS_Handle);
							GNSS_ParseBuffer(&GNSS_Handle);
				           HAL_Delay(250);
				           GNSS_SetMode(&GNSS_Handle,Automotiv);
				           HAL_Delay(250);
							DBG(DBG_MAIN, DBG_I,"Day: %d-%d-%d \r\n", GNSS_Handle.day, GNSS_Handle.month,GNSS_Handle.year);
							DBG(DBG_MAIN, DBG_I,"Time: %d:%d:%d \r\n", GNSS_Handle.hour, GNSS_Handle.min,GNSS_Handle.sec);
							DBG(DBG_MAIN, DBG_I,"Status of fix: %d \r\n", GNSS_Handle.fixType);
							DBG(DBG_MAIN, DBG_I,"Latitude: %ld \r\n", GNSS_Handle.lat);
							DBG(DBG_MAIN, DBG_I,"Longitude: %ld \r\n",GNSS_Handle.lon);
							DBG(DBG_MAIN, DBG_I,"Height above ellipsoid: %d \r\n", GNSS_Handle.height);
							DBG(DBG_MAIN, DBG_I,"Height above mean sea level: %d \r\n", GNSS_Handle.hMSL);
							DBG(DBG_MAIN, DBG_I,"Ground Speed (2-D): %d \r\n", GNSS_Handle.gSpeed);
							DBG(DBG_MAIN, DBG_I,"Unique ID: %x %x %x %x %x \n\r",
									GNSS_Handle.uniqueID[0], GNSS_Handle.uniqueID[1],
									GNSS_Handle.uniqueID[2], GNSS_Handle.uniqueID[3],
									GNSS_Handle.uniqueID[4], GNSS_Handle.uniqueID[5]);
							DBG(DBG_MAIN, DBG_I,"HW version: %s\n", GNSS_Handle.hwVersion);
							Timer = HAL_GetTick();
			}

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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI
                              |RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_11;
  RCC_OscInitStruct.LSIDiv = RCC_LSI_DIV1;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the SYSCLKSource, HCLK, PCLK1 and PCLK2 clocks dividers
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK3|RCC_CLOCKTYPE_HCLK
                              |RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1
                              |RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.AHBCLK3Divider = RCC_SYSCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSI, RCC_MCODIV_2);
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
