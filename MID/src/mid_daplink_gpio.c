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
  * FileName     : mid_daplink_gpio.c   
  * Version      : v1.0     
  * Author       : MAX-GitHub-Z         
  * Date         : 2025-09-21         
  * Description  :    
  * Function List:  
  * Toolchain : RealView Development Suite
  *             RealView Microcontroller Development Kit (MDK)
  *             ARM Developer Suite (ADS)
  *             Keil uVision
  **********************************************************
 */
 
 
 
#include "mid_daplink_gpio.h"
#include "DAP_config.h"
 #include "DAP.h"
 
#if ( DAP_SWD != 0 )

#if ( DAP_JTAG != 0 )
const GPIO_InitTypeDef INIT_SWD_TDI = {
  PIN_TDI_MASK,
  GPIO_MODE_INPUT,
	GPIO_NOPULL,
	GPIO_SPEED_FREQ_HIGH,
};
#endif //#if ( DAP_JTAG != 0 )

const GPIO_InitTypeDef INIT_SWD_TDO = {
  PIN_TDO_MASK,
  GPIO_MODE_INPUT,
	GPIO_NOPULL,
	GPIO_SPEED_FREQ_HIGH,
};

const GPIO_InitTypeDef INIT_SWD_SWCLK_SWDIO = {
  PIN_SWCLK_TCK_MASK | PIN_SWDIO_TMS_MASK,
  GPIO_MODE_OUTPUT_PP,
	GPIO_PULLUP,
	GPIO_SPEED_FREQ_HIGH,
};
 
 
 
 /** Setup SWD I/O pins: SWCLK, SWDIO, and nRESET.
  Configures the DAP Hardware I/O pins for Serial Wire Debug (SWD) mode:
  - SWCLK, SWDIO, nRESET to output mode and set to default high level.
  - TDI, TDO, nTRST to HighZ mode (pins are unused in SWD mode).
*/ 
void PORT_SWD_SETUP()
{
  PIN_SWCLK_TCK_PORT->BSRR = (PIN_SWCLK_TCK_MASK | PIN_SWDIO_TMS_MASK);

#if ( DAP_JTAG != 0 )
  GPIO_INIT(PIN_TDI_PORT,       INIT_SWD_TDI);
#endif  
  GPIO_INIT(PIN_TDO_PORT,       INIT_SWD_TDO);
  
#if defined ( BLUEPILL ) && defined ( SWD_REMAP )
  AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_DISABLE;
#endif
  
  GPIO_INIT(PIN_SWCLK_TCK_PORT, INIT_SWD_SWCLK_SWDIO);
  
  PIN_nRESET_OUT(0U);
  Delayms(100);
  PIN_nRESET_OUT(1U);
}

#endif //#if ( DAP_SWD != 0 )


 #if ( DAP_JTAG != 0 )

const GPIO_InitTypeDef INIT_JTAG_TDO = {
  PIN_TDO_MASK,
  GPIO_MODE_INPUT,
	GPIO_NOPULL,
	GPIO_SPEED_FREQ_HIGH,
};

const GPIO_InitTypeDef INIT_JTAG_TCK_TMS = {
  PIN_SWCLK_TCK_MASK | PIN_SWDIO_TMS_MASK,
  GPIO_MODE_OUTPUT_PP,
	GPIO_PULLUP,
	GPIO_SPEED_FREQ_HIGH,
};

const GPIO_InitTypeDef INIT_JTAG_TDI = {
  PIN_TDI_MASK,
  GPIO_MODE_OUTPUT_PP,
	GPIO_PULLUP,
	GPIO_SPEED_FREQ_HIGH,
};

 
 
/** Setup JTAG I/O pins: TCK, TMS, TDI, TDO, nTRST, and nRESET.
  Configures the DAP Hardware I/O pins for JTAG mode:
  - TCK, TMS, TDI, nTRST, nRESET to output mode and set to high level.
  - TDO to input mode.
*/ 
void PORT_JTAG_SETUP()
{
  PIN_SWCLK_TCK_PORT->BSRR = PIN_SWCLK_TCK_MASK | PIN_SWDIO_TMS_MASK;
  PIN_TDI_PORT      ->BSRR = PIN_TDI_MASK;
  
  GPIO_INIT(PIN_TDO_PORT,       INIT_JTAG_TDO);
  GPIO_INIT(PIN_TDI_PORT,       INIT_JTAG_TDI);
  
#if defined ( BLUEPILL ) && defined ( SWD_REMAP )
  AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_DISABLE;
#endif
  
  GPIO_INIT(PIN_SWCLK_TCK_PORT, INIT_JTAG_TCK_TMS);
  
  PIN_nRESET_OUT(0U);
  HAL_Delay(100);
  PIN_nRESET_OUT(1U);
}

const GPIO_InitTypeDef INIT_OFF_TDI = {
  PIN_TDI_MASK,
  GPIO_MODE_INPUT,
	GPIO_NOPULL,
	GPIO_SPEED_FREQ_HIGH,
};

#endif //#if ( DAP_JTAG != 0 )

const GPIO_InitTypeDef INIT_OFF_TCK_TMS = {
  PIN_SWCLK_TCK_MASK | PIN_SWDIO_TMS_MASK,
  GPIO_MODE_INPUT,
	GPIO_NOPULL,
	GPIO_SPEED_FREQ_HIGH,
};

const GPIO_InitTypeDef INIT_OFF_TDO = {
  PIN_TDO_MASK,
  GPIO_MODE_INPUT,
	GPIO_NOPULL,
	GPIO_SPEED_FREQ_HIGH,
};

const GPIO_InitTypeDef INIT_OFF_nRESET = {
  (PIN_nRESET_MASK),
  GPIO_MODE_INPUT,
	GPIO_PULLUP,
	GPIO_SPEED_FREQ_HIGH,
};

/** Disable JTAG/SWD I/O Pins.
Disables the DAP Hardware I/O pins which configures:
- TCK/SWCLK, TMS/SWDIO, TDI, TDO, nTRST, nRESET to High-Z mode.
*/
void PORT_OFF()
{
#if defined ( BLUEPILL ) && defined ( SWD_REMAP )
  AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_DISABLE;
#endif
  
  GPIO_INIT(PIN_SWCLK_TCK_PORT, INIT_OFF_TCK_TMS);
  
#if ( DAP_JTAG != 0 )
  GPIO_INIT(PIN_TDI_PORT,       INIT_OFF_TDI);
  GPIO_INIT(PIN_TDO_PORT,       INIT_OFF_TDO);
#endif
  
  GPIO_INIT(PIN_nRESET_PORT,    INIT_OFF_nRESET);
}

//-----Soft reset + Hard reset-------------------------------------------------
#define PIN_SWCLK_SET PIN_SWCLK_TCK_SET
#define PIN_SWCLK_CLR PIN_SWCLK_TCK_CLR

#define PIN_DELAY() PIN_DELAY_SLOW(DAP_Data.clock_delay)

#define RST_CLOCK_CYCLE()                \
  PIN_SWCLK_CLR();                       \
  PIN_DELAY();                           \
  PIN_SWCLK_SET();                       \
  PIN_DELAY()

#define RST_WRITE_BIT(bit)               \
  PIN_SWDIO_OUT(bit);                    \
  PIN_SWCLK_CLR();                       \
  PIN_DELAY();                           \
  PIN_SWCLK_SET();                       \
  PIN_DELAY()

#define RST_READ_BIT(bit)                \
  PIN_SWCLK_CLR();                       \
  PIN_DELAY();                           \
  bit = PIN_SWDIO_IN();                  \
  PIN_SWCLK_SET();                       \
  PIN_DELAY()



uint8_t RST_Transfer(uint32_t request, uint32_t data)
{
  uint32_t ack;                                                                 \
  uint32_t bit;                                                                 \
  uint32_t val;                                                                 \
  uint32_t parity;                                                              \
  uint32_t n;                                                                   \
  \
  /* Packet Request */                                                          \
  parity = 0U;                                                                  \
  RST_WRITE_BIT(1U);                     /* Start Bit */                        \
  bit = request >> 0;                                                           \
  RST_WRITE_BIT(bit);                    /* APnDP Bit */                        \
  parity += bit;                                                                \
  bit = request >> 1;                                                           \
  RST_WRITE_BIT(bit);                    /* RnW Bit */                          \
  parity += bit;                                                                \
  bit = request >> 2;                                                           \
  RST_WRITE_BIT(bit);                    /* A2 Bit */                           \
  parity += bit;                                                                \
  bit = request >> 3;                                                           \
  RST_WRITE_BIT(bit);                    /* A3 Bit */                           \
  parity += bit;                                                                \
  RST_WRITE_BIT(parity);                 /* Parity Bit */                       \
  RST_WRITE_BIT(0U);                     /* Stop Bit */                         \
  RST_WRITE_BIT(1U);                     /* Park Bit */                         \
  \
  /* Turnaround */                                                              \
  PIN_SWDIO_OUT_DISABLE();                                                      \
  for (n = DAP_Data.swd_conf.turnaround; n; n--) {                              \
    RST_CLOCK_CYCLE();                                                          \
  }                                                                             \
  \
  /* Acknowledge response */                                                    \
  RST_READ_BIT(bit);                                                            \
  ack  = bit << 0;                                                              \
  RST_READ_BIT(bit);                                                            \
  ack |= bit << 1;                                                              \
  RST_READ_BIT(bit);                                                            \
  ack |= bit << 2;                                                              \
  \
  /* Data transfer */                                                           \
  /* Turnaround */                                                              \
  for (n = DAP_Data.swd_conf.turnaround; n; n--) {                              \
    RST_CLOCK_CYCLE();                                                          \
  }                                                                             \
  PIN_SWDIO_OUT_ENABLE();                                                       \
  /* Write data */                                                              \
  val = data;                                                                   \
  parity = 0U;                                                                  \
  for (n = 32U; n; n--) {                                                       \
    RST_WRITE_BIT(val);              /* Write WDATA[0:31] */                    \
    parity += val;                                                              \
    val >>= 1;                                                                  \
  }                                                                             \
  RST_WRITE_BIT(parity);             /* Write Parity Bit */                     \
  PIN_SWDIO_OUT_ENABLE();                                                       \
  PIN_SWDIO_OUT(1U);                                                            \
  return ((uint8_t)ack);                                                        \
}
void vResetTarget(uint8_t bit)
{
  uint32_t i;
  //soft-reset for Cortex-M
  RST_Transfer(0x00000CC5, 0xE000ED0C); //set AIRCR address
  for (i=0; i<100; i++);
  RST_Transfer(0x00000CDD, 0x05FA0007); //set RESET data
  for (i=0; i<100; i++);
  RST_Transfer(0x00000CC5, 0xE000ED0C); //repeat
  for (i=0; i<100; i++);
  RST_Transfer(0x00000CDD, 0x05FA0007);
  
  if (bit & 1)  PIN_nRESET_HIGH();
  else          PIN_nRESET_LOW();
}
