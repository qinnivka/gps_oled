/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 qinnivka
 */

#include "usart.h"
#include <string.h>

/**
 * @brief  GPS USART driver — USART1 (MX-initialized hardware)
 *
 * @note   MX_USART1_UART_Init() in main.c configures huart1.
 *         Call USART1_StartRxIT() once after MX init to begin receiving.
 *
 *         IRQ-driven byte-by-byte RX with line buffering:
 *         CR (0x0D) is skipped, LF (0x0A) marks end-of-line.
 */

/* Private defines -----------------------------------------------------------*/
#define TXT_Max_Len     256U

/* Private variables ---------------------------------------------------------*/
static char  IntBuf[TXT_Max_Len];
static char  TransBuf[TXT_Max_Len];
static volatile uint8_t  LineReceivedFlag = 0;
static volatile uint32_t RxByteCount      = 0;
static volatile uint32_t ErrorCount       = 0;
static uint16_t IntBufCursor = 0;
static uint8_t  rx_byte;

/* ---------------------------------------------------------------------------*/
/**
 * @brief  Start interrupt-driven single-byte reception
 * @note   Call once after MX_USART1_UART_Init().
 */
void USART1_StartRxIT(void)
{
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

/* ---------------------------------------------------------------------------*/
/* ---------------------------------------------------------------------------*/
/**
 * @brief  HAL UART RX complete callback (weak override)
 *
 * @note   Skips CR (0x0D).  On LF (0x0A) or NUL, the accumulated line is
 *         transferred and LineReceivedFlag raised.  Re-arms IT for next byte.
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance != USART1)
        return;

    uint8_t data = rx_byte;
    RxByteCount++;

    if (data == '\r')   /* skip CR — GPS sends \r\n */
    {
        /* re-arm and return — don't buffer the CR */
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
        return;
    }

    if (data == '\n' || data == '\0')
    {
        /* Line complete */
        IntBuf[IntBufCursor] = '\0';
        IntBufCursor = 0;
        strcpy(TransBuf, IntBuf);
        LineReceivedFlag = 1;
    }
    else
    {
        if (IntBufCursor < TXT_Max_Len - 1)
        {
            IntBuf[IntBufCursor] = data;
            IntBufCursor++;
        }
    }

    /* Re-arm the single-byte IT receive */
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

/* ---------------------------------------------------------------------------*/
/**
 * @brief  HAL UART error callback — restart reception on any error
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        ErrorCount++;
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
    }
}

/* ---------------------------------------------------------------------------*/
void USART1_SendChar(char *pData, uint16_t Size)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)pData, Size, HAL_MAX_DELAY);
}

/* ---------------------------------------------------------------------------*/
uint8_t USART1_IsLineReceived(void)
{
    return LineReceivedFlag;
}

/* ---------------------------------------------------------------------------*/
void USART1_ClearLineFlag(void)
{
    LineReceivedFlag = 0;
}

/* ---------------------------------------------------------------------------*/
char *USART1_GetLine(void)
{
    return TransBuf;
}

/* ---------------------------------------------------------------------------*/
uint32_t USART1_GetRxCount(void)
{
    return RxByteCount;
}

/* ---------------------------------------------------------------------------*/
uint32_t USART1_GetErrorCount(void)
{
    return ErrorCount;
}
