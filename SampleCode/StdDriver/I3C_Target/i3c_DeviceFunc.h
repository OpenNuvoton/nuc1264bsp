/**************************************************************************//**
 * @file     i3c_DeviceFunc.c
 * @version  V3.00
 * @brief    i3c_DeviceFunc header file.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2025 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "NuMicro.h"

// <i> Set to wait ENTDAA CCC.
#define DA_ASSIGNED_MODE        (0)

// <i> Select the Device as Target Role.
#define DEVICE_CONTROLLER_ROLE  (0)

// <i> Show detail interrupt status on UART.
//#define DGBINT          printf
#ifndef DGBINT
    #define DGBINT(...)
#endif


#define I3C1_TGT_SA         (0x68)
#define I3C1_TGT_MID        (0xA501UL)
#define I3C1_TGT_PID        (0xB2468ACEUL)
#define I3C1_VT1_SA         (0x69)
#define I3C1_VT1_MID        (I3C1_TGT_MID + 1)
#define I3C1_VT1_PID        (I3C1_TGT_PID + 1)
#define I3C1_VT2_SA         (0x6A)
#define I3C1_VT2_MID        (I3C1_TGT_MID + 2)
#define I3C1_VT2_PID        (I3C1_TGT_PID + 2)

extern const uint8_t        g_TgtDA[];
extern const uint8_t        g_TgtSA[];
extern volatile uint32_t    g_I3CDevRx[I3C_DEVICE_RX_BUF_CNT], g_I3CDevTx[I3C_DEVICE_EXTTX_BUF_CNT];


/*---------------------------------------------------------------------------------------------------------*/
/* Functions and variables declaration                                                                     */
/*---------------------------------------------------------------------------------------------------------*/
void     I3C_Init(I3C_DEVICE_T *dev);
void     I3C_IRQFunc(I3C_DEVICE_T *dev);
void     I3C_TargetRole(I3C_DEVICE_T *dev, uint32_t u32IsInit);
int32_t  I3C_FuncIBIRequest(I3C_DEVICE_T *dev, uint32_t mdb, uint32_t payload, uint32_t len);
