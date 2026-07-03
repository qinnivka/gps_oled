/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 qinnivka
 */

#include "GPSproc.h"
#include "usart.h"
#include <string.h>

/**
 * @brief  GPS NMEA sentence processor
 *
 * @note   Handles:
 *           $--GGA → extracts altitude  (field 9)
 *           $--RMC → extracts status, time, date, lat/lng, hemispheres
 *
 */

/* Global GPS data instance --------------------------------------------------*/

struct GeoData GData = {
    .SatTime   = "000000.00",
    .SuccLoc   = "V",
    .Latitude  = "0000.00000",
    .LatSphere = "N",
    .LongTitu  = "00000.00000",
    .LngSphere = "E",
    .SatDate   = "NFOUND",   /* yymmdd */
    .Altitude  = "",
};

/* ---------------------------------------------------------------------------*/
uint8_t App_Extract_NMEA(const char *SorceStr, int TargetPos,
                         char *OutPut, int SizeOutPut)
{
    const char *pStart = SorceStr;
    const char *pEnd;
    int TargetField = 0;
    int lenth;

    while (*pStart && TargetField < TargetPos)
    {
        if (*pStart == ',')
            TargetField++;
        pStart++;
    }

    if (TargetField != TargetPos)
        return 0;

    pEnd = pStart;
    while (*pEnd && *pEnd != ',')
        pEnd++;

    lenth = pEnd - pStart;
    if (lenth >= SizeOutPut)
        lenth = SizeOutPut - 1;

    memcpy(OutPut, pStart, lenth);
    OutPut[lenth] = '\0';

    return 1;
}

/* ---------------------------------------------------------------------------*/
void GPS_DataProc(char *nmea_line)
{
    /* $--GGA — altitude */
    if (strncmp(nmea_line + 3, "GGA", 3) == 0)
    {
        App_Extract_NMEA(nmea_line, 9, GData.Altitude, 8);
        // USART1_SendChar removed: sending data back to GPS module may confuse it
    }
    /* $--RMC — recommended minimum navigation */
    else if (strncmp(nmea_line + 3, "RMC", 3) == 0)
    {
        /* Field 2 — status: A=valid, V=invalid */
        App_Extract_NMEA(nmea_line, 2, GData.SuccLoc, 2);

        /* Field 1 — UTC time */
        App_Extract_NMEA(nmea_line, 1, GData.SatTime, 16);

        /* Field 9 — UTC date, convert ddmmyy (NMEA) → yymmdd */
        {
            char raw[7];
            App_Extract_NMEA(nmea_line, 9, raw, 7);
            if (raw[0])
            {
                GData.SatDate[0] = raw[4];   /* yy */
                GData.SatDate[1] = raw[5];
                GData.SatDate[2] = raw[2];   /* mm */
                GData.SatDate[3] = raw[3];
                GData.SatDate[4] = raw[0];   /* dd */
                GData.SatDate[5] = raw[1];
                GData.SatDate[6] = '\0';
            }
        }

        /* Field 4 — latitude hemisphere N/S */
        App_Extract_NMEA(nmea_line, 4, GData.LatSphere, 2);

        /* Field 3 — latitude */
        App_Extract_NMEA(nmea_line, 3, GData.Latitude, 16);

        /* Field 6 — longitude hemisphere E/W */
        App_Extract_NMEA(nmea_line, 6, GData.LngSphere, 2);

        /* Field 5 — longitude */
        App_Extract_NMEA(nmea_line, 5, GData.LongTitu, 16);
    }
}
