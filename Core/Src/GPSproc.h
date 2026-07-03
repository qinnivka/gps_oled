/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 qinnivka
 */

#ifndef __GPSPROC_H
#define __GPSPROC_H

#include <stdint.h>

/**
 * @brief  GPS NMEA sentence processing module
 *
 * @note   Parses $--GGA (altitude) and $--RMC (position, time, date).
 *         Call GPS_DataProc() from the main loop when a complete NMEA line
 *         has been received via USART1_IsLineReceived().
 */

/* GPS data structure --------------------------------------------------------*/
struct GeoData
{
    char Altitude[16];   /* Altitude (from GGA field 9)      */
    char SatTime[16];    /* UTC time  (from RMC field 1)     */
    char LongTitu[16];   /* Longitude (from RMC field 5)     */
    char Latitude[16];   /* Latitude  (from RMC field 3)     */
    char SatDate[16];    /* UTC date  (from RMC field 9 → yymmdd) */
    char SuccLoc[2];     /* Status    (from RMC field 2): A=valid, V=invalid */
    char LngSphere[2];   /* Longitude hemisphere (RMC field 6): E/W */
    char LatSphere[2];   /* Latitude  hemisphere (RMC field 4): N/S */
};

/* Global GPS data instance --------------------------------------------------*/
extern struct GeoData GData;

/* Exported functions --------------------------------------------------------*/

uint8_t App_Extract_NMEA(const char *SorceStr, int TargetPos,
                         char *OutPut, int SizeOutPut);

void GPS_DataProc(char *nmea_line);

#endif /* __GPSPROC_H */
