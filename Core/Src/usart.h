/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 qinnivka
 */

#ifndef __USART_H
#define __USART_H

#include "stm32f1xx_hal.h"

/**
 * @brief  GPS USART module — USART1 driver (MX-initialized)
 *
 * @note   USART1: PA9-TX, PA10-RX, 9600-8N1 (initialized by MX_USART1_UART_Init)
 *         Call USART1_StartRxIT() after MX init to begin interrupt-driven RX.
 */

/* Exported variables --------------------------------------------------------*/
extern UART_HandleTypeDef huart1;   /* defined by MX in main.c */

/* Exported functions prototypes ---------------------------------------------*/
void     USART1_StartRxIT(void);        /* kick off IT reception */
void     USART1_SendChar(char *pData, uint16_t Size);
uint8_t  USART1_IsLineReceived(void);
void     USART1_ClearLineFlag(void);
char    *USART1_GetLine(void);
uint32_t USART1_GetRxCount(void);       /* debug: total RX bytes */
uint32_t USART1_GetErrorCount(void);    /* debug: total RX errors */

#endif /* __USART_H */
