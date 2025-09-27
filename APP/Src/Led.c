/**
  ************************* Copyright ********************** 
  *
  *          (C) Copyright 2025,China.
  *                    All Rights Reserved
  *                              
  *                 https://github.com/MAX-GitHub-Z/
  *                 email:3014759318@qq.com
  *                 QQ   :3014759318
  *    
  * FileName     : Led.c   
  * Version      : v1.0     
  * Author       : MAX-GitHub-Z         
  * Date         : 2025-07-21         
  * Description  :    
  * Function List:  
  * Toolchain : RealView Development Suite
  *             RealView Microcontroller Development Kit (MDK)
  *             ARM Developer Suite (ADS)
  *             Keil uVision
  **********************************************************
 */

#include "Led.h"

uint8_t u8LedMode =0;
uint8_t u8LedRunFlag =0;

#define LED_FLASH_ON()  (u8LedRunFlag = 0)
#define LED_FLASH_OFF()  (u8LedRunFlag = 1)

#if defined ( BLUEPILL ) //Bluepill Board

void LedConnectedOn(void)     { LED_CONNECTED_PORT->BRR  = LED_CONNECTED_MASK;  } //Low active
void LedConnectedOff(void)    { LED_CONNECTED_PORT->BSRR = LED_CONNECTED_MASK;  }
void LedConnectedToggle(void) { LED_CONNECTED_PORT->ODR ^= LED_CONNECTED_MASK;  }

void LedRunningOn(void)       { LED_RUNNING_PORT->BRR    = LED_RUNNING_MASK;    } //Low active
void LedRunningOff(void)      { LED_RUNNING_PORT->BSRR   = LED_RUNNING_MASK;    }
void LedRunningToggle(void)   { LED_RUNNING_PORT->ODR   ^= LED_RUNNING_MASK;    }

#else //all other Board

void LedConnectedOn(void)     { LED_CONNECTED_PORT->BSRR = LED_CONNECTED_MASK;  } //High active
void LedConnectedOff(void)    { LED_CONNECTED_PORT->BRR  = LED_CONNECTED_MASK;  }
void LedConnectedToggle(void) { LED_CONNECTED_PORT->ODR ^= LED_CONNECTED_MASK;  }

void LedRunningOn(void)       { LED_RUNNING_PORT->BSRR   = LED_RUNNING_MASK;    } //High active
void LedRunningOff(void)      { LED_RUNNING_PORT->BRR    = LED_RUNNING_MASK;    }
void LedRunningToggle(void)   { LED_RUNNING_PORT->ODR   ^= LED_RUNNING_MASK;    }

#endif //#if defined ( BLUEPILL )

/*LED配置*/
const GPIO_InitTypeDef INIT_LED_CONNECTED = {
  LED_CONNECTED_MASK,
	GPIO_PULLUP,
  GPIO_MODE_OUTPUT_PP,
	GPIO_SPEED_FREQ_HIGH,
};

const GPIO_InitTypeDef INIT_LED_RUNNING = {
  LED_RUNNING_MASK,
	GPIO_PULLUP,
  GPIO_MODE_OUTPUT_PP,
	GPIO_SPEED_FREQ_HIGH,
};
/*LED 初始化*/
void LEDS_SETUP (void)
{
#if defined LED_CONNECTED_RCC
  RCC->APB2ENR |= LED_CONNECTED_RCC;
  LED_CONNECTED_PORT->BRR = LED_CONNECTED_MASK;
  HAL_GPIO_Init(LED_CONNECTED_PORT, (GPIO_InitTypeDef *)&INIT_LED_CONNECTED);
#endif
  
#if defined LED_RUNNING_RCC
  RCC->APB2ENR |= LED_RUNNING_RCC;
  LED_RUNNING_PORT->BRR = LED_RUNNING_MASK;
  HAL_GPIO_Init(LED_RUNNING_PORT, (GPIO_InitTypeDef *)&INIT_LED_RUNNING);  
#endif
  LedRunningOff();
}


void LedConnectedOut(uint16_t bit)
{
  LedRunningOff();
  u8LedMode =LED_MODE_200MS;
  
  LED_FLASH_ON();
}

void LedRunningOut(uint16_t bit)
{
  LedConnectedOn();
  u8LedMode = LED_MODE_400MS;
  
  if (bit & 1)
  {
    LED_FLASH_OFF();
    LedRunningOn();
  }
  else
  {
    LED_FLASH_ON();
    LedRunningOff();
  }
}

/*DAP 运行时的指示灯*/
CoreDescriptor_t * pCoreDescriptor;
const CoreDescriptor_t CoreDescriptor = {
  &LedConnectedOut,
  &LedRunningOut,
};

/*控制 DAP 运行指示灯 主函数调用 后续可以弄成线程*/
void LED_SWITCH()
{
	static uint32_t LedSysTick = 0;
	if(0 == u8LedRunFlag)
	{
		/*暂停计时*/
		LedSysTick = HAL_GetTick();
			return;
	}
	switch(u8LedMode)
	{
		case LED_MODE_200MS:
			if(HAL_GetTick() - LedSysTick >= 200)
			{
					
			}
			break;
		
		case LED_MODE_400MS:
			if(HAL_GetTick() - LedSysTick >= 200)
			{
					
			}
			break;
		
		default:
			break;
	}
	
	
}


