/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 qinnivka
 */

#ifndef __OLED_H
#define __OLED_H

#define FONTSIZE_BIG 8
#define FONTSIZE_SML 6
#define OLED_MODE_CLEAN  0x00
#define OLED_MODE_OVERWRITE 0x10



#include "stm32f1xx_hal.h"

extern uint8_t DisplayBuf [8][128] ;
extern uint8_t IMG_Custom [];





void OLED_SetBit (uint8_t dat, uint8_t cmd );
void OLED_SendBit (uint8_t dat);
void OLED_SendBytes (uint8_t *data, uint8_t size);
void OLED_Init (void);
void OLED_SetCursorP (uint8_t x, uint8_t page);
void OLED_CleanPage (void);
void OLED_ReversePage (void);
void OLED_Update (void);
void OLED_DrawImage (uint8_t PosX,  uint8_t PosY, uint8_t width,  uint8_t height, uint8_t * Image);
void OLED_DrawChar (uint8_t PosX, uint8_t PosY, uint8_t Char, uint8_t size);
void OLED_DrawString (uint8_t PosX, uint8_t PosY, char *string, uint8_t Fsize);
void OLED_DrawHans(uint8_t disx,  uint8_t disy, char* text);

#endif 


