/******************************************************************************
 * @file     global_variable.h
 * @version  V3.00
 * @brief    Global Variable header file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2026 Nuvoton Technology Corp. All rights reserved.
*******************************************************************************/
#ifndef __GLOBAL_VARIABLE_H__
#define __GLOBAL_VARIABLE_H__

#include <stdint.h>
#include "NuMicro.h"

#ifdef __cplusplus
extern "C"
{
#endif


/** @addtogroup LLSI_Y_Cable_Library_Driver LLSI Y-cable Library Driver
  @{
*/

/** @addtogroup Global_Variable_Driver Global Variable Driver
  @{
*/

/** @addtogroup Global_Variable_EXPORTED_CONSTANTS Global Variable Exported Constants
  @{
*/

#define HCLK_CLK 40000000

enum eLEDType
{
    Type_GRB = 0,
    Type_RGB = 1,
};

enum eDirection
{
    Dir_Forward = 0,
    Dir_Backward = 1,
};

enum eMusicAction
{
    Music_POP = 0x01,
    Music_JAZZ = 0x02,
    Music_Mixed = 0x03,
};

enum eColorTable
{
    eColorRed = 0,
    eColorOrange,
    eColorYellow,
    eColorGreen,
    eColorCyan,
    eColorBlue,
    eColorIndigo,
    eColorPurple
};

#define TIMER_FRAME_UPDATE 25U
#define LED_MODE_COUNT 11U

#define TOTAL_LED_AREA 6U
/* LED Gen2 amount setting */
/* Note: The definition of LED strip count and LED number will affect the compiled SRAM size.
 *       For every 10 additional LEDs, approximately 0.03K more SRAM space is required. */
#define LED_GEN2_MAX_SUPPORT_PORT   TOTAL_LED_AREA
#define LED_GEN2_MAX_STRIP_COUNT    1U
#define LED_GEN2_DEFAULT_LED_NUMBER 30U
#define LED_GEN2_MAX_LED_NUMBER     (LED_GEN2_MAX_STRIP_COUNT * LED_GEN2_DEFAULT_LED_NUMBER)
/* Static Y cable mode data */
#define PIX_Y_CABLE_RESET    25U   // 250 us
#define PIX_Y_CABLE_H        4U    // 40  us
#define PIX_Y_CABLE_L        1U    // 10  us
#define PIX_Y_CABLE          (PIX_Y_CABLE_RESET + PIX_Y_CABLE_H + PIX_Y_CABLE_L)
#define PIX_COMMAND_ID       1U
#define PIX_CONTROL_CMD      (PIX_Y_CABLE + PIX_COMMAND_ID)
#define BYTE_Y_CABLE         (PIX_Y_CABLE * 3U)
#define BYTE_COMMAND_ID      (PIX_COMMAND_ID * 3U)
#define BYTE_CONTROL_CMD     (PIX_CONTROL_CMD * 3U)

#define cStripA_LED 30U
#if((cStripA_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
#define LED_STRIPA_LEN (cStripA_LED * 3U)
#else
#define LED_STRIPA_LEN ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))
#endif

#define cStripB_LED 30U
#if((cStripB_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
#define LED_STRIPB_LEN (cStripB_LED * 3U)
#else
#define LED_STRIPB_LEN ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))
#endif

#define cFAN1_LED   30U
#if((cFAN1_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
#define LED_FAN1LED_LEN (cFAN1_LED * 3U)
#else
#define LED_FAN1LED_LEN ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))
#endif

#define cFAN2_LED   30U
#if((cFAN2_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
#define LED_FAN2LED_LEN (cFAN2_LED * 3U)
#else
#define LED_FAN2LED_LEN ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))
#endif

#define cFAN3_LED   30U
#if((cFAN3_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
#define LED_FAN3LED_LEN (cFAN3_LED * 3U)
#else
#define LED_FAN3LED_LEN ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))
#endif

#define cFAN4_LED   30U
#if((cFAN4_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
#define LED_FAN4LED_LEN (cFAN4_LED * 3U)
#else
#define LED_FAN4LED_LEN ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))
#endif

/* Interrupt priority level */
#define INT_PRIORITY_HIGHEST    0
#define INT_PRIORITY_HIGH       1
#define INT_PRIORITY_NORMAL     2
#define INT_PRIORITY_LOW        3

/*@}*/ /* end of group Global_Variable_EXPORTED_CONSTANTS */

/** @addtogroup Global_Variable_EXPORTED_STRUCT Global Variable Exported Struct
  @{
*/

struct LED_Setting_Tag;
typedef void (*LED_FUNC)(volatile struct LED_Setting_Tag* LED_Setting);

typedef struct LED_Setting_Tag
{
    uint32_t  TimeCounter;    // 0
    uint8_t   AP_Sync;        // 0
    uint8_t   LEDNum;         // 100
    uint8_t   LightingMode;   // 1
    uint8_t   Color_R;        // 255
    uint8_t   Color_G;        // 0
    uint8_t   Color_B;        // 0
    uint8_t   Brightness;     // 0xFF
    uint8_t   Speed;          // 0
    uint8_t   Direction;      // Dir_Forward
    uint8_t   LED_Type;       // Type_GRB
    uint8_t   fPDMA_Done;     // 1
    uint8_t   RandomFlag;     // 1
    uint32_t  Random;         // 0
    LED_FUNC  Mode_FUNC;      // FUNC_Static
    uint8_t*  LED_Data;
    uint8_t   Main_Volume;    // 0
    uint8_t   Left_Volume;    // 0
    uint8_t   Right_Volume;   // 0
    uint8_t   Music_Action;   // Music_POP
    uint32_t  Array_Size;
    uint8_t   LLSI_Num;
    uint8_t   ColorIndex;
    uint16_t  LED_Offset;
} LED_Setting_T;

/* LLSI port GPIO setting table */
typedef struct
{
    GPIO_T * IO_Port;
    uint32_t IO_Number;
    uint32_t IO_Bit;
    uint32_t IO_IRQn;
    uint32_t IO_MFP_OFFSET;
    uint32_t IO_PDIO_OFFSET;
    uint32_t IO_GPIO_MSK;
    uint32_t IO_LLSI_MSK;
} LED_LLSI_IO_SETTING;

/* The all Gen2 strip setting of all port */
typedef struct
{
    uint32_t Fixed_ID;
    uint32_t LED_Number;
    LED_Setting_T LEDSetting;
    uint8_t Sequence;
} LED_Gen2_Strip_T;

typedef struct
{
    uint8_t Control_Flag;
    uint8_t Control_Status;
    uint8_t Control_ID;
    uint8_t Strip_Count;
    uint8_t Use_Gen2;
    uint8_t ClearData_Flag;
    uint8_t LLSI_INT_Count;
    LED_Gen2_Strip_T LED_Gen2_Setting[LED_GEN2_MAX_STRIP_COUNT + 1U];
} LED_Gen2_Setting_T;

/*@}*/ /* end of group LED_Gen2_Control_EXPORTED_STRUCT */

/** @cond HIDDEN_SYMBOLS */
extern uint32_t TimeCounterFrameUpdate;
extern uint8_t LED_Frame_Update_flag;
extern void * const Mode_Function[LED_MODE_COUNT];

extern __attribute__((aligned(4))) uint8_t StripALEDData[LED_STRIPA_LEN];
extern __attribute__((aligned(4))) volatile LED_Setting_T StripA_LEDSetting;
extern __attribute__((aligned(4))) uint8_t StripBLEDData[LED_STRIPB_LEN];
extern __attribute__((aligned(4))) volatile LED_Setting_T StripB_LEDSetting;
extern __attribute__((aligned(4))) uint8_t FAN1LEDData[LED_FAN1LED_LEN];
extern __attribute__((aligned(4))) volatile LED_Setting_T FAN1_LEDSetting;
extern __attribute__((aligned(4))) uint8_t FAN2LEDData[LED_FAN2LED_LEN];
extern __attribute__((aligned(4))) volatile LED_Setting_T FAN2_LEDSetting;
extern __attribute__((aligned(4))) uint8_t FAN3LEDData[LED_FAN3LED_LEN];
extern __attribute__((aligned(4))) volatile LED_Setting_T FAN3_LEDSetting;
extern __attribute__((aligned(4))) uint8_t FAN4LEDData[LED_FAN4LED_LEN];
extern __attribute__((aligned(4))) volatile LED_Setting_T FAN4_LEDSetting;

extern uint8_t *LED_Data_Array_Mapping[TOTAL_LED_AREA];
extern const uint32_t LED_Data_Array_Size[TOTAL_LED_AREA];
extern volatile LLSI_T *LLSI_Port_Mapping[TOTAL_LED_AREA];

extern const LED_LLSI_IO_SETTING LED_LLSI_IO_Setting[TOTAL_LED_AREA];
extern volatile LED_Setting_T *LED_Mapping[TOTAL_LED_AREA];
extern volatile LED_Setting_T *PDMA_Mapping[TOTAL_LED_AREA];

extern void PDMA_SetREQSEL(uint32_t u32Ch);

extern __attribute__((aligned(4))) volatile LED_Gen2_Setting_T LED_Gen2_Port_Setting[LED_GEN2_MAX_SUPPORT_PORT];

/** @endcond HIDDEN_SYMBOLS */

/*@}*/ /* end of group Global_Variable_Driver */

/*@}*/ /* end of group LLSI_Y_Cable_Library_Driver */

#ifdef __cplusplus
}
#endif

#endif  /* __GLOBAL_VARIABLE_H__ */
