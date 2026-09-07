/**************************************************************************//**
 * @file     led_gen2_control.c
 * @version  V3.00
 * @brief    Control AP6112Y by using LLSI interface sample file.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2026 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#include <stdlib.h>
#include "NuMicro.h"
#include "led_control.h"
#include "led_gen2_control.h"

/* Interrupt service routines are invoked by the vector table only, so they are not
   exported through a header file. These declarations make a compatible declaration
   visible at the point of definition (MISRA C:2012 Rule 8.4). */
#if (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_TIMER)
void CAPTURE_TIMER_HANDLER(void);
#elif (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_BPWM)
void CAPTURE_BPWM_HANDLER(void);
#endif
void GPAB_IRQHandler(void);
void GPCDF_IRQHandler(void);

/** @addtogroup LLSI_Y_Cable_Library_Driver LLSI Y-cable Library Driver
  @{
*/

/** @addtogroup LED_Gen2_Control_Driver LED Gen2 Control Driver
  @{
*/

/** @addtogroup LED_Gen2_Control_EXPORTED_FUNCTIONS LED Gen2 Control Exported Functions
  @{
*/

/** @cond HIDDEN_SYMBOLS */
static volatile uint8_t u8SettingFlag = 0;

void * const Gen2Mode_Function[LED_MODE_COUNT] = {FUNC_Off, FUNC_Static, FUNC_Breathing, FUNC_Strobe, FUNC_Cycling,
                                                  FUNC_Random, FUNC_Music, FUNC_Wave, FUNC_Spring, FUNC_Water,
                                                  FUNC_Rainbow
                                                 };

/* Initial User LED Setting */
#define cUser_LED 30U
#define LED_USER_LEN (((cUser_LED * 3U) > ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U))) ? (cUser_LED * 3U) : ((LED_GEN2_MAX_LED_NUMBER * 3U) + (LED_GEN2_MAX_STRIP_COUNT * 3U)))
static __attribute__((aligned(4))) uint8_t UserLEDData[LED_USER_LEN];
static __attribute__((aligned(4))) volatile LED_Setting_T User_LEDSetting = {0, 0, 100, 1, 255, 0, 0, 0xFF, 0, Dir_Forward, Type_GRB,
                                                                             1, 1, 0, FUNC_Static, UserLEDData, 0, 0, 0, Music_POP, cUser_LED * 3U, 0, eColorRed, 0
                                                                            };

/* The all Gen2 strip setting of all port */
__attribute__((aligned(4))) volatile LED_Gen2_Setting_T LED_Gen2_Port_Setting[LED_GEN2_MAX_SUPPORT_PORT];
/* The setting of current Gen2 control port */
__attribute__((aligned(4))) volatile LED_Gen2_Ctrl_T Gen2_Ctrl;
/* LED Gen2 detect result error code (set by LED_Gen2_Control_Port(), read by application) */
volatile uint8_t LED_Gen2_Detect_Err_Code = DETECT_ERR_CODE_NOERR;
/* Data */
/* Descriptor table */
#define LED_Gen2_PDMA_DESC_NUM    11U   // Total dexcriptior table for single strip control
/* 0: Set Setup_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY
   1: Set LLSI_PCNT
   2: Transfer Y_Cable data (Burst 3 words)
   3: Transfer Y_Cable data (Single 20 words)
   4: Set LLSI_PCNT
   5: Transfer command + ID data (Burst 3 words)
   6: Transfer command + ID data (Single 1 word)
   7: Set Data_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY
   8: Set LLSI_PCNT
   9: Transfer LED data (Burst 3 words)
   10: Transfer LED data (Single mode)
*/
static volatile DSCT_T StripA_PDMA_DESC[(uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_Gen2_PDMA_DESC_NUM];
static volatile DSCT_T StripB_PDMA_DESC[(uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_Gen2_PDMA_DESC_NUM];
static volatile DSCT_T Fan1LED_PDMA_DESC[(uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_Gen2_PDMA_DESC_NUM];
static volatile DSCT_T Fan2LED_PDMA_DESC[(uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_Gen2_PDMA_DESC_NUM];
static volatile DSCT_T Fan3LED_PDMA_DESC[(uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_Gen2_PDMA_DESC_NUM];
static volatile DSCT_T Fan4LED_PDMA_DESC[(uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_Gen2_PDMA_DESC_NUM];
volatile DSCT_T* LED_Gen2_PDMA_DESC[LED_GEN2_MAX_SUPPORT_PORT] =
{
    StripA_PDMA_DESC, StripB_PDMA_DESC,
    Fan1LED_PDMA_DESC, Fan2LED_PDMA_DESC,
    Fan3LED_PDMA_DESC, Fan4LED_PDMA_DESC,
};

/* LED strip detect */
static volatile uint8_t *LED_Gen2_ACK_Width;
static volatile uint32_t LED_Gen2_ACK_Count = 0;
static volatile uint8_t LED_Gen2_ACK_Done_Flag = 0;
static volatile uint8_t LED_Gen2_One_ACK_Flag = 0;

/* LED setting */
#define LED_Gen2_Setting_Default 0xC00000UL
#define BLUE_DIMMING_Pos   0U
#define RED_DIMMING_Pos    8U
#define SEL_CUR_Pos        13U
#define SEL_LED_CUR        0x0U
#define SEL_LED_ID         0x1U
#define GREEN_DIMMING_Pos  16U
#define PWM_FREQ_Pos       22U
#define PWM_FREQ_1250      0x0U
#define PWM_FREQ_2500      0x1U
#define PWM_FREQ_5000      0x2U
#define PWM_FREQ_10000     0x3U

/* Static Y cable mode data */
#define PIX_Y_CABLE_RESET    25U   // 250 us
#define PIX_Y_CABLE_H        4U    // 40  us
#define PIX_Y_CABLE_L        1U    // 10  us
#define PIX_Y_CABLE          (PIX_Y_CABLE_RESET + PIX_Y_CABLE_H + PIX_Y_CABLE_L)
#define PIX_COMMAND_ID       1U
#define PIX_CONTROL_CMD      (PIX_Y_CABLE + PIX_COMMAND_ID)
static const uint32_t Pix_Y_Cable      = PIX_Y_CABLE;
static const uint32_t Pix_Command_ID   = PIX_COMMAND_ID;
#define BYTE_Y_CABLE         (PIX_Y_CABLE * 3U)
#define BYTE_COMMAND_ID      (PIX_COMMAND_ID * 3U)
#define BYTE_CONTROL_CMD     (PIX_CONTROL_CMD * 3U)
#define WORD_Y_CABLE         (((BYTE_Y_CABLE) + 3U) / 4U)
#define WORD_COMMAND_ID      (((BYTE_COMMAND_ID) + 3U) / 4U)
#define WORD_CONTROL_CMD     (((BYTE_CONTROL_CMD) + 3U) / 4U)
static const __attribute__((aligned(4))) uint8_t Data_Y_Cable[WORD_Y_CABLE * 4U] =
{
    /* 250 us (L) Reset */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00,
    /* 40 us (H) */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF,
    /* 10 us (L) */
    0x00, 0x00, 0x00,
    /* Dummy to align word */
    0x00, 0x00,
};

/* Setting for Gen2 control command */
#define Setup_Period  ((((uint32_t)HCLK_CLK / 1000000U) * 10U) / 24U)          // PCLK * (10 us / 24 bits)
#define Setup_T1H     (((((uint32_t)HCLK_CLK / 1000000U) * 10U) / 24U) << 16U)  // PCLK * (10 us / 24 bits)
static const uint32_t Setup_LLSI_PERIOD_DUTY[2] = {Setup_Period, Setup_T1H};

#define Data_Period   ((((uint32_t)HCLK_CLK / 1000000U) * 12U) / 10U)          // PCLK * 1.2 us
#define Data_T1H      (((((uint32_t)HCLK_CLK / 1000000U) * 9U) / 10U) << 16U)   // PCLK * 0.9 us
#define Data_T0H      (((((uint32_t)HCLK_CLK / 1000000U) * 3U) / 10U) << 0U)    // PCLK * 0.3 us
static const uint32_t Data_LLSI_PERIOD_DUTY[2] = {Data_Period, (Data_T1H | Data_T0H)};

enum Y_CABLE_CMD
{
    CMD_SET_ID = 0x01,
    CMD_CLEAN_ID,
    CMD_CHECK_ID,
    CMD_SPECIFY_ID,
};
#define REMAP_COMMAND_ID_BYTER(command, id) ((((id) & 0xF00U) >> 8U) | (((command) & 0x00FU) << 4U))
#define REMAP_COMMAND_ID_BYTEG(command, id) (((command) & 0xFF0U) >> 4U)
#define REMAP_COMMAND_ID_BYTEB(command, id) ((id) & 0x0FFU)
static __attribute__((aligned(4))) uint8_t Data_CMD_ID[WORD_COMMAND_ID * 4U];
static uint16_t LLSI_Command_ID[16] =
{
    0x924,    //4'b0000 = 100100100100
    0x926,    //4'b0001 = 100100100110
    0x934,    //4'b0010 = 100100110100
    0x936,    //4'b0011 = 100100110110
    0x9A4,    //4'b0100 = 100110100100
    0x9A6,    //4'b0101 = 100110100110
    0x9B4,    //4'b0110 = 100110110100
    0x9B6,    //4'b0111 = 100110110110
    0xD24,    //4'b1000 = 110100100100
    0xD26,    //4'b1001 = 110100100110
    0xD34,    //4'b1010 = 110100110100
    0xD36,    //4'b1011 = 110100110110
    0xDA4,    //4'b1100 = 110110100100
    0xDA6,    //4'b1101 = 110110100110
    0xDB4,    //4'b1110 = 110110110100
    0xDB6,    //4'b1111 = 110110110110
};
#define PIX_COMMAND_ID_DUMMY  (PIX_COMMAND_ID + 4U)
#define BYTE_COMMAND_ID_DUMMY (PIX_COMMAND_ID_DUMMY * 3U)
#define WORD_COMMAND_ID_DUMMY (((BYTE_COMMAND_ID_DUMMY) + 3U) / 4U)

/* Static Feedback mode data */
#define PIX_FEEDBACK_RESET  25U   // 250 us
#define PIX_FEEDBACK_H1     2U    // 20  us
#define PIX_FEEDBACK_L      1U    // 10  us
#define PIX_FEEDBACK_H2     5U    // 50  us
#define PIX_ENTER_FEEDBACK  (PIX_FEEDBACK_RESET + PIX_FEEDBACK_H1 + PIX_FEEDBACK_L + PIX_FEEDBACK_H2)
#define BYTE_ENTER_FEEDBACK (PIX_ENTER_FEEDBACK * 3U)
#define WORD_ENTER_FEEDBACK (((BYTE_ENTER_FEEDBACK) + 3U) / 4U)
static const uint32_t Pix_Enter_Feedback  = PIX_ENTER_FEEDBACK;
static const __attribute__((aligned(4))) uint8_t Data_Enter_Feedback[WORD_ENTER_FEEDBACK * 4U] =
{
    /* 250 us (L) Reset */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00,
    /* 20 us (H1) */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 10 us (L) */
    0x00, 0x00, 0x00,
    /* 50 us (H2) */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Dummy to align word */
    0xFF
};

/* Static TH20 mode data */
#define PIX_TH20_RESET1     25U   // 250 us
#define PIX_TH20_H          2U    // 20  us
#define PIX_TH20_RESET2     25U   // 250 us
#define PIX_ENTER_TH20      (PIX_TH20_RESET1 + PIX_TH20_H + PIX_TH20_RESET2)
#define BYTE_ENTER_TH20     (PIX_ENTER_TH20 * 3U)
#define WORD_ENTER_TH20     (((BYTE_ENTER_TH20) + 3U) / 4U)
/** @endcond HIDDEN_SYMBOLS */

/**
  * @brief  Initialize capture timer/BPWM for Gen2 LED feedback detection.
  * @return None
  * @details This function configures the timer or BPWM module to capture Gen2 LED
  *          acknowledge waveform length.
  */
void Init_Gen2_LED_Capture(void)
{
    /* Set unused Timer/BPWM to count Gen2 LED feedback waveform length */
#if (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_TIMER)
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Enable module clock */
    CLK_EnableModuleClock(CAPTURE_TIMER_MODULE);

    /* Select module clock source */
    CLK_SetModuleClock(CAPTURE_TIMER_MODULE, CAPTURE_TIMER_CLK_SRC, (uint32_t)0U);

    /* Lock protected registers */
    SYS_LockReg();

    /* Unit Time Counter = 1 us */
    CAPTURE_TIMER->CTL = TIMER_ONESHOT_MODE | (CAPTURE_TIMER_PRESCALER - 1U);
    TIMER_EnableInt(CAPTURE_TIMER);
    NVIC_EnableIRQ(CAPTURE_TIMER_IRQN);

    /* Change interrupt priority to normal */
    NVIC_SetPriority(CAPTURE_TIMER_IRQN, INT_PRIORITY_NORMAL);

#elif (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_BPWM)
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Enable module clock */
    CLK_EnableModuleClock(CAPTURE_BPWM_MODULE);

    /* Lock protected registers */
    SYS_LockReg();

    /* Unit BPWM Counter = 1 us */
    BPWM_SET_PRESCALER(CAPTURE_BPWM, (uint32_t)0U, CAPTURE_BPWM_PRESCALER - 1U);
    BPWM_EnablePeriodInt(CAPTURE_BPWM, (uint32_t)0U, (uint32_t)0U);
    NVIC_EnableIRQ(CAPTURE_BPWM_IRQN);

    /* Change interrupt priority to normal */
    NVIC_SetPriority(CAPTURE_BPWM_IRQN, INT_PRIORITY_NORMAL);
#endif
}

#if (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_TIMER)
void CAPTURE_TIMER_HANDLER(void)
{
    TIMER_ClearIntFlag(CAPTURE_TIMER);

    LED_Gen2_ACK_Done_Flag = 1;
}
#elif (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_BPWM)
void CAPTURE_BPWM_HANDLER(void)
{
    BPWM_ClearPeriodIntFlag(CAPTURE_BPWM, (uint32_t)0U);
    BPWM_ForceStop(CAPTURE_BPWM, (uint32_t)0U);
    CAPTURE_BPWM->CNTCLR = BPWM_CNTCLR_CNTCLR0_Msk;

    LED_Gen2_ACK_Done_Flag = 1;
}
#endif

/**
  * @brief  Set Gen2 control settings for the specified port.
  * @param[in]  target_port The target port number for Gen2 control.
  * @return None
  * @details This function configures the Gen2 control structure for the target port.
  */
void LED_Gen2_Set_Ctrl_Setting(uint8_t target_port)
{
    /* Set configuration for current control target port */
    Gen2_Ctrl.Current_Port = target_port;
    Gen2_Ctrl.Control_Data = PDMA_Mapping[target_port]->LED_Data;
    Gen2_Ctrl.fPDMA_Done = &PDMA_Mapping[target_port]->fPDMA_Done;
    Gen2_Ctrl.PDMA_Number = target_port;
}

/**
  * @brief  Calculate the PDMA transfer count value.
  * @param[in]  tx_count The number of PDMA transfers to be performed.
  * @return The calculated PDMA transfer count value with the bit field shifted
  *         to the correct position of PDMA_DSCT_CTL_TXCNT_Pos.
  * @details This function calculates the PDMA transfer count register value by
  *          subtracting 1 from the given transfer count and shifting it to the
  *          correct bit position defined by PDMA_DSCT_CTL_TXCNT_Pos.
  * @note  The tx_count parameter must be greater than 0 to avoid underflow
  *        caused by the subtraction of 1U before the bit shift operation.
  */
static uint32_t LED_Gen2_PDMA_TxCount(uint32_t tx_count)
{
    return ((tx_count - 1U) << PDMA_DSCT_CTL_TXCNT_Pos);
}

/**
  * @brief  Configure PDMA descriptor tables and transfer Gen2 LED data.
  * @param[in]  target_port The target port number for data transfer.
  * @return None
  * @details This function sets up PDMA scatter-gather descriptor tables for Gen2
  *          Y-cable control commands and LED data transmission.
  */
void LED_Gen2_Transfer_Data(uint8_t target_port)
{
    uint32_t i;
    uint32_t j;
    uint32_t word_size;
    static const uint32_t Pix_Command_ID_Dummy  = PIX_COMMAND_ID_DUMMY;
    static const __attribute__((aligned(4))) uint8_t Data_Specify_ID_Dummy[16][WORD_COMMAND_ID_DUMMY * 4U] =
    {
        {0x49, 0x9A, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 0  & Dummy 0x00
        {0x49, 0x9A, 0x26, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 1  & Dummy 0x00
        {0x49, 0x9A, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 2  & Dummy 0x00
        {0x49, 0x9A, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 3  & Dummy 0x00
        {0x49, 0x9A, 0xA4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 4  & Dummy 0x00
        {0x49, 0x9A, 0xA6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 5  & Dummy 0x00
        {0x49, 0x9A, 0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 6  & Dummy 0x00
        {0x49, 0x9A, 0xB6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 7  & Dummy 0x00
        {0x4D, 0x9A, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 8  & Dummy 0x00
        {0x4D, 0x9A, 0x26, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 9  & Dummy 0x00
        {0x4D, 0x9A, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 10 & Dummy 0x00
        {0x4D, 0x9A, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 11 & Dummy 0x00
        {0x4D, 0x9A, 0xA4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 12 & Dummy 0x00
        {0x4D, 0x9A, 0xA6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 13 & Dummy 0x00
        {0x4D, 0x9A, 0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 14 & Dummy 0x00
        {0x4D, 0x9A, 0xB6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},    // Specify + 15 & Dummy 0x00
    };

    /* Clear PDMA flag */
    PDMA_Mapping[target_port]->fPDMA_Done = 0;

    j = 0U;
    for(i = 1U; i < (LED_Gen2_Port_Setting[target_port].Strip_Count + 1U); i++)
    {
        uint32_t desc_index = j * (uint32_t)LED_Gen2_PDMA_DESC_NUM;

        /* Set Setup_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 0U].CTL =
            LED_Gen2_PDMA_TxCount(2U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
            PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 0U].SA = (uint32_t)&Setup_LLSI_PERIOD_DUTY;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 0U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->PERIOD;

        /* Set LLSI_PCNT */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 1U].CTL =
            PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
            PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 1U].SA = (uint32_t)&Pix_Y_Cable;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 1U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->PCNT;

        /* Transfer Y_Cable data (Burst 3 words) */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 2U].CTL =
            LED_Gen2_PDMA_TxCount(3U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
            PDMA_REQ_BURST | PDMA_BURST_4 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 2U].SA = (uint32_t)&Data_Y_Cable;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 2U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->DATA;

        /* Transfer Y_Cable data */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 3U].CTL =
            LED_Gen2_PDMA_TxCount(WORD_Y_CABLE - 3U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
            PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 3U].SA = (uint32_t)&Data_Y_Cable + 12U;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 3U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->DATA;

        /* Set LLSI_PCNT */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 4U].CTL =
            PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
            PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 4U].SA = (uint32_t)&Pix_Command_ID_Dummy;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 4U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->PCNT;

        /* Transfer command + ID data (Burst 2 words) */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 5U].CTL =
            LED_Gen2_PDMA_TxCount(2U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
            PDMA_REQ_BURST | PDMA_BURST_2 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 5U].SA = (uint32_t)&Data_Specify_ID_Dummy[i][0];
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 5U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->DATA;

        /* Transfer command + ID data (Single 2 words) */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 6U].CTL =
            LED_Gen2_PDMA_TxCount(WORD_COMMAND_ID_DUMMY - 2U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
            PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 6U].SA = (uint32_t)&Data_Specify_ID_Dummy[i][0] + 8U;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 6U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->DATA;

        /* Set Data_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 7U].CTL =
            LED_Gen2_PDMA_TxCount(2U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
            PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 7U].SA = (uint32_t)&Data_LLSI_PERIOD_DUTY;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 7U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->PERIOD;

        /* Set LLSI_PCNT */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 8U].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
            PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 8U].SA = (uint32_t)&LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LED_Number;
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 8U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->PCNT;

        uint32_t byte_size = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LED_Number * 3U;
        if((byte_size % 4U) != 0U)
        {
            word_size = (byte_size / 4U) + 1U;
        }
        else
        {
            word_size = (byte_size / 4U);
        }

        /* Transfer LED data (Burst 3 words) */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 9U].CTL =
            LED_Gen2_PDMA_TxCount(3U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
            PDMA_REQ_BURST | PDMA_BURST_4 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 9U].SA = (uint32_t)(&LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Data[LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Offset]);
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 9U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->DATA;

        /* Transfer LED data (Single mode) */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 10U].CTL =
            LED_Gen2_PDMA_TxCount(word_size - 3U) |
            PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
            PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
            PDMA_OP_SCATTER;
        /* Configure source address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 10U].SA = (uint32_t)(&LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Data[12U + LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Offset]);
        /* Configure destination address */
        LED_Gen2_PDMA_DESC[target_port][desc_index + 10U].DA = (uint32_t)&LLSI_Port_Mapping[target_port]->DATA;
        j++;
    }
    uint32_t last_desc_index = j * (uint32_t)LED_Gen2_PDMA_DESC_NUM - 1U;
    /* Change last descriptor to basic mode */
    LED_Gen2_PDMA_DESC[target_port][last_desc_index].CTL
        = (LED_Gen2_PDMA_DESC[target_port][last_desc_index].CTL & ~PDMA_DSCT_CTL_OPMODE_Msk) | PDMA_OP_BASIC;

    /* Set LLSI interrupt count */
    LED_Gen2_Port_Setting[target_port].LLSI_INT_Count = 3U * i;

    /* Start LLSI PDMA transfer */
    PDMA_SetTransferMode(target_port, PDMA_LLSI0 + target_port, TRUE, (uint32_t)&LED_Gen2_PDMA_DESC[target_port][0]);    // PDMA_LLSI0 = 36
}

/**
  * @brief  Check Gen2 LED acknowledge signal.
  * @param[in]  one_ACK Set to 1 to wait for single ACK, 0 for all ACKs.
  * @param[in]  timeout_us Timeout value in microseconds.
  * @return None
  * @details This function configures GPIO interrupt to capture the Gen2 LED acknowledge signal.
  */
void LED_Gen2_Check_ACK(uint8_t one_ACK, uint32_t timeout_us)
{
    /* Change MFP to GPIO */
    *(uint32_t *)(SYS_BASE + LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_MFP_OFFSET) =
        (*(uint32_t *)(SYS_BASE + LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_MFP_OFFSET) & \
         (~LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_GPIO_MSK));

    /* Enable GPIO interrupt to get ACK pulse */
    GPIO_EnableInt(LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_Port,
                   LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_Number,
                   GPIO_INT_BOTH_EDGE);

    /* Change interrupt priority to highest */
    NVIC_SetPriority(LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_IRQn, INT_PRIORITY_HIGHEST);

    /* Set ACK Width Recoard Array */
    LED_Gen2_ACK_Width = Gen2_Ctrl.Control_Data;
    LED_Gen2_ACK_Count = 0;

#if (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_TIMER)
    /* Wait for ACK pulse width */
    CAPTURE_TIMER->CMP = timeout_us;

    /* Start Timer */
    LED_Gen2_ACK_Done_Flag = 0;
    LED_Gen2_One_ACK_Flag = one_ACK;
    TIMER_Start(CAPTURE_TIMER);
#elif (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_BPWM)
    /* Wait for ACK pulse width */
    CAPTURE_BPWM->PERIOD = timeout_us;

    /* Start Timer */
    LED_Gen2_ACK_Done_Flag = 0;
    LED_Gen2_One_ACK_Flag = one_ACK;
    BPWM_Start(CAPTURE_BPWM, (uint32_t)0U);
#endif
}

/**
  * @brief  Wait for Gen2 LED ACK completion.
  * @return 1 if ACK is done, 0 if not yet complete.
  * @details This function checks whether the Gen2 LED acknowledge signal has been received.
  */
uint8_t LED_Gen2_Wait_ACK_Done(void)
{
    /* Check ACK done */
    if(LED_Gen2_ACK_Done_Flag)
    {
        LED_Gen2_ACK_Done_Flag = 0;

        /* Change interrupt priority to normal */
        NVIC_SetPriority(LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_IRQn, INT_PRIORITY_NORMAL);

        /* Change MFP to LLSI */
        *(uint32_t *)(SYS_BASE + LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_MFP_OFFSET) =
            (*(uint32_t *)(SYS_BASE + LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_MFP_OFFSET) & \
             (~LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_GPIO_MSK)) | \
            LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_LLSI_MSK;

        /* Disable GPIO Interrupt */
        GPIO_DisableInt(LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_Port,
                        LED_LLSI_IO_Setting[Gen2_Ctrl.Current_Port].IO_Number);

        return 1;
    }

    /* Not done yet */
    return 0;
}

/**
  * @brief  Send Gen2 control command with specified ID.
  * @param[in]  cmd The command to send.
  * @param[in]  id The target LED strip ID.
  * @return None
  * @details This function sends a Gen2 control command via PDMA with Y-cable protocol.
  */
void LED_Gen2_Control_CMD_ID(uint8_t cmd, uint8_t id)
{
    /* Clear PDMA flag */
    *Gen2_Ctrl.fPDMA_Done = 0;

    /* Set Setup_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].CTL =
        LED_Gen2_PDMA_TxCount(2U) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].SA = (uint32_t)&Setup_LLSI_PERIOD_DUTY;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PERIOD;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].SA = (uint32_t)&Pix_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer Y_Cable data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].CTL =
        LED_Gen2_PDMA_TxCount(WORD_Y_CABLE) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].SA = (uint32_t)&Data_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].SA = (uint32_t)&Pix_Command_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Command + ID */
    Data_CMD_ID[0] = REMAP_COMMAND_ID_BYTER(LLSI_Command_ID[cmd], LLSI_Command_ID[id]);
    Data_CMD_ID[1] = REMAP_COMMAND_ID_BYTEG(LLSI_Command_ID[cmd], LLSI_Command_ID[id]);
    Data_CMD_ID[2] = REMAP_COMMAND_ID_BYTEB(LLSI_Command_ID[cmd], LLSI_Command_ID[id]);

    /* Transfer command + ID data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].CTL =
        LED_Gen2_PDMA_TxCount(WORD_COMMAND_ID) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_BASIC;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].SA = (uint32_t)Data_CMD_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI interrupt count */
    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LLSI_INT_Count = 2U;

    /* Start LLSI PDMA transfer */
    PDMA_SetTransferMode(Gen2_Ctrl.Current_Port, PDMA_LLSI0 + Gen2_Ctrl.Current_Port, TRUE, (uint32_t)&LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0]);    // PDMA_LLSI0 = 36
    LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);

    switch(cmd)
    {
        case CMD_SET_ID:
        {
            /* Wait transfer done */
            while(*Gen2_Ctrl.fPDMA_Done == 0U)
            {
                /* Wait */
            }

            /* Get one ACK, max width is 85 us */
            LED_Gen2_Check_ACK(1U, 85U);

            break;
        }
        case CMD_CHECK_ID:
        {
            /* Wait transfer done */
            while(*Gen2_Ctrl.fPDMA_Done == 0U)
            {
                /* Wait */
            }

            /* Get all ACK, max width is 85 us */
            LED_Gen2_Check_ACK(0U, 85U);

            break;
        }
        case CMD_CLEAN_ID:
        case CMD_SPECIFY_ID:
        {
            break;
        }
        default:
        {
            break;
        }
    }
}

/**
  * @brief  Get the LED number from Gen2 LED strip.
  * @param[in]  id The target LED strip ID.
  * @return None
  * @details This function queries the Gen2 LED strip to get the number of LEDs.
  */
void LED_Gen2_Get_LED_Number(uint8_t id)
{
    /* Clear PDMA flag */
    *Gen2_Ctrl.fPDMA_Done = 0;

    /* Set Setup_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].CTL =
        LED_Gen2_PDMA_TxCount(2U) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].SA = (uint32_t)&Setup_LLSI_PERIOD_DUTY;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PERIOD;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].SA = (uint32_t)&Pix_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer Y_Cable data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].CTL =
        LED_Gen2_PDMA_TxCount(WORD_Y_CABLE) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].SA = (uint32_t)&Data_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].SA = (uint32_t)&Pix_Command_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Command + ID */
    Data_CMD_ID[0] = REMAP_COMMAND_ID_BYTER(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);
    Data_CMD_ID[1] = REMAP_COMMAND_ID_BYTEG(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);
    Data_CMD_ID[2] = REMAP_COMMAND_ID_BYTEB(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);

    /* Transfer command + ID data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].CTL =
        LED_Gen2_PDMA_TxCount(WORD_COMMAND_ID) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].SA = (uint32_t)Data_CMD_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].SA = (uint32_t)&Pix_Enter_Feedback;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer Feedback_mode data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].CTL =
        LED_Gen2_PDMA_TxCount(WORD_ENTER_FEEDBACK) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_BASIC;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].SA = (uint32_t)&Data_Enter_Feedback;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI interrupt count */
    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LLSI_INT_Count = 2U;

    /* Start LLSI PDMA transfer */
    PDMA_SetTransferMode(Gen2_Ctrl.Current_Port, PDMA_LLSI0 + Gen2_Ctrl.Current_Port, TRUE, (uint32_t)&LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0]);    // PDMA_LLSI0 = 36
    LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);

    /* Wait transfer done */
    while(*Gen2_Ctrl.fPDMA_Done == 0U)
    {
        /* Wait */
    }

    /* Get all ACK, max width is 160 us */
    LED_Gen2_Check_ACK(0U, 160U);
}

/**
  * @brief  Set the SEL_CUR register of Gen2 LED strip.
  * @param[in]  id The target LED strip ID.
  * @param[in]  sel_cur The current selection value to set.
  * @return None
  * @details This function sets the current selection register of the specified Gen2 LED strip.
  */
void LED_Gen2_Set_SEL_CUR(uint8_t id, uint8_t sel_cur)
{
    uint32_t i;
    uint32_t setting;
    uint8_t setting_byte1;
    uint8_t setting_byte2;
    uint8_t setting_byte3;
    static const uint32_t Pix_Enter_TH20  = PIX_ENTER_TH20;
    static const __attribute__((aligned(4))) uint8_t Data_Enter_TH20[WORD_ENTER_TH20 * 4U] =
    {
        /* 250 us (L) Reset1 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00,
        /* 20 us (H) */
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        /* 250 us (L) Reset1 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00
    };

    /* Clear PDMA flag */
    *Gen2_Ctrl.fPDMA_Done = 0;

    /* Set Setup_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].CTL =
        LED_Gen2_PDMA_TxCount(2U) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].SA = (uint32_t)&Setup_LLSI_PERIOD_DUTY;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PERIOD;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].SA = (uint32_t)&Pix_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer Y_Cable data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].CTL =
        LED_Gen2_PDMA_TxCount(WORD_Y_CABLE) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].SA = (uint32_t)&Data_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].SA = (uint32_t)&Pix_Command_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Command + ID */
    Data_CMD_ID[0] = REMAP_COMMAND_ID_BYTER(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);
    Data_CMD_ID[1] = REMAP_COMMAND_ID_BYTEG(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);
    Data_CMD_ID[2] = REMAP_COMMAND_ID_BYTEB(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);

    /* Transfer command + ID data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].CTL =
        LED_Gen2_PDMA_TxCount(WORD_COMMAND_ID) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].SA = (uint32_t)Data_CMD_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].SA = (uint32_t)&Pix_Enter_TH20;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer TH20_mode data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].CTL =
        LED_Gen2_PDMA_TxCount(WORD_ENTER_TH20) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].SA = (uint32_t)&Data_Enter_TH20;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set Data_LLSI_PERIOD_FUTY to LLSI_PERIOD and LLSI_DUTY */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][7].CTL =
        LED_Gen2_PDMA_TxCount(2U) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][7].SA = (uint32_t)&Data_LLSI_PERIOD_DUTY;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][7].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PERIOD;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][8].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][8].SA = (uint32_t)&LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LED_Gen2_Setting[id].LED_Number;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][8].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Set SEL_CUR */
    setting = (uint32_t)LED_Gen2_Setting_Default | \
              ((uint32_t)0x1FU << (uint32_t)BLUE_DIMMING_Pos) |   // Blue Dimming
              ((uint32_t)0x1FU << (uint32_t)RED_DIMMING_Pos) |    // Red Dimming
              ((uint32_t)sel_cur << (uint32_t)SEL_CUR_Pos) |     // SEL_CUR
              ((uint32_t)0x1FU << (uint32_t)GREEN_DIMMING_Pos);   // Green Dimming
    setting_byte1 = (uint8_t)((setting & 0x00FF00UL) >>  8U);
    setting_byte2 = (uint8_t)((setting & 0xFF0000UL) >> 16U);
    setting_byte3 = (uint8_t) (setting & 0x0000FFUL);
    for(i = 0; i < LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LED_Gen2_Setting[id].LED_Number; i++)
    {
        uint32_t control_data_index = i * 3U;

        Gen2_Ctrl.Control_Data[control_data_index] = setting_byte1;
        Gen2_Ctrl.Control_Data[control_data_index + 1U] = setting_byte2;
        Gen2_Ctrl.Control_Data[control_data_index + 2U] = setting_byte3;
    }
    {
        uint32_t control_data_size = i * 3U;

        if((control_data_size % 4U) != 0U)
        {
            i = (control_data_size / 4U) + 1U;
        }
        else
        {
            i = control_data_size / 4U;
        }
    }

    /* Transfer SEL_CUR setting */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][9].CTL =
        LED_Gen2_PDMA_TxCount(i) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_BASIC;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][9].SA = (uint32_t)Gen2_Ctrl.Control_Data;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][9].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI interrupt count */
    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LLSI_INT_Count = 3;

    /* Start LLSI PDMA transfer */
    PDMA_SetTransferMode(Gen2_Ctrl.Current_Port, PDMA_LLSI0 + Gen2_Ctrl.Current_Port, TRUE, (uint32_t)&LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0]);    // PDMA_LLSI0 = 36
    LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);
}

/**
  * @brief  Get feedback data from Gen2 LED strip.
  * @param[in]  id The target LED strip ID.
  * @return None
  * @details This function sends feedback request and captures the response from the Gen2 LED strip.
  */
void LED_Gen2_Get_Feedback(uint8_t id)
{
    /* Clear PDMA flag */
    *Gen2_Ctrl.fPDMA_Done = 0;

    /* Set Setup_LLSI_PERIOD_DUTY to LLSI_PERIOD and LLSI_DUTY */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].CTL =
        LED_Gen2_PDMA_TxCount(2U) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_INC |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].SA = (uint32_t)&Setup_LLSI_PERIOD_DUTY;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PERIOD;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].SA = (uint32_t)&Pix_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][1].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer Y_Cable data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].CTL =
        LED_Gen2_PDMA_TxCount(WORD_Y_CABLE) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].SA = (uint32_t)&Data_Y_Cable;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][2].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].SA = (uint32_t)&Pix_Command_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][3].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Command + ID */
    Data_CMD_ID[0] = REMAP_COMMAND_ID_BYTER(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);
    Data_CMD_ID[1] = REMAP_COMMAND_ID_BYTEG(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);
    Data_CMD_ID[2] = REMAP_COMMAND_ID_BYTEB(LLSI_Command_ID[CMD_SPECIFY_ID], LLSI_Command_ID[id]);

    /* Transfer command + ID data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].CTL =
        LED_Gen2_PDMA_TxCount(WORD_COMMAND_ID) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].SA = (uint32_t)Data_CMD_ID;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][4].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI_PCNT */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].CTL =
        PDMA_WIDTH_32 | PDMA_SAR_FIX | PDMA_DAR_FIX |
        PDMA_REQ_BURST | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_SCATTER;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].SA = (uint32_t)&Pix_Enter_Feedback;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][5].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->PCNT;

    /* Transfer Feedback_mode data */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].CTL =
        LED_Gen2_PDMA_TxCount(WORD_ENTER_FEEDBACK) |
        PDMA_WIDTH_32 | PDMA_SAR_INC | PDMA_DAR_FIX |
        PDMA_REQ_SINGLE | PDMA_BURST_128 | PDMA_TBINTDIS_DISABLE |
        PDMA_OP_BASIC;
    /* Configure source address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].SA = (uint32_t)&Data_Enter_Feedback;
    /* Configure destination address */
    LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][6].DA = (uint32_t)&LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]->DATA;

    /* Set LLSI interrupt count */
    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LLSI_INT_Count = 2U;

    /* Start LLSI PDMA transfer */
    PDMA_SetTransferMode(Gen2_Ctrl.Current_Port, PDMA_LLSI0 + Gen2_Ctrl.Current_Port, TRUE, (uint32_t)&LED_Gen2_PDMA_DESC[Gen2_Ctrl.Current_Port][0]);    // PDMA_LLSI0 = 36
    LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);

    /* Wait transfer done */
    while(*Gen2_Ctrl.fPDMA_Done == 0U)
    {
        /* Wait */
    }

    /* Get all ACK, max width is 160 us */
    LED_Gen2_Check_ACK(0U, 160U);
}

/**
  * @brief  Merge fixed ID from Gen2 LED feedback data.
  * @param[in]  id The target LED strip ID.
  * @return The merged 32-bit fixed ID value.
  * @details This function decodes the feedback data to extract the fixed ID of the Gen2 LED strip.
  */
uint32_t LED_Gen2_Merge_Fixed_ID(uint8_t id)
{
    uint32_t i;
    uint32_t strip_id = 0;
    (void)id;

    /* Merge fixed ID of current strip */
    for(i = 0U; (i < LED_Gen2_ACK_Count) && (i < 32U); i++)
    {
        if(Gen2_Ctrl.Control_Data[i] > (uint8_t)LED_GEN2_FIXED_ID_CODE_LENGTH)
        {
            /* Bit 1 */
            strip_id |= (uint32_t)1U << (31U - i);
        }
    }

    /* Return ID */
    return strip_id;
}

/**
  * @brief  Control all Gen2 LED ports detection and initialization.
  * @return None
  * @details This function performs Gen2 LED detection, ID assignment, and initialization
  *          for all supported ports.
  */
void LED_Gen2_Control_Port(void)
{
    static volatile uint32_t Total_LED_Gen2_Num;

    switch(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status)
    {
        /* No action */
        case 0x00:
        {
            break;
        }
        /* Clean all dynamic ID */
        case 0x01:
        {
            /* Clean target ID */
            LED_Gen2_Control_CMD_ID(CMD_CLEAN_ID, 0x00);

            /* Change status to wait transfer done */
            LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x02;

            break;
        }
        /* Clear all LED data */
        case 0x02:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                /* Change LLSI and PDMA setting to transfer LED data */
                LLSI_Initial(Gen2_Ctrl.Current_Port);
                PDMA_Initial(Gen2_Ctrl.Current_Port);

                Clear_LED_Data(LED_Mapping[Gen2_Ctrl.Current_Port]);
                LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);

                /* Change status to wait transfer done */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x03;
            }

            break;
        }
        /* Wait transfer done */
        case 0x03:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                /* Change LLSI and PDMA setting for LED Gen2 control */
                LED_Gen2_LLSI_PDMA_Init(Gen2_Ctrl.Current_Port);

                /* Initial to start set dynamic ID */
                /* Start from ID = 0x01 */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID = 1;

                /* Clear strip count */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count = 0;

                /* Change status to start set ID loop */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x04;
            }

            break;
        }
        /* Set dynamic ID */
        case 0x04:
        {
            /* Check strip count is not larger than 15 (max strip number in spec) */
            if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count < 15U)
            {
                /* Set target ID */
                LED_Gen2_Control_CMD_ID(CMD_SET_ID, LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                /* Change status to wait ACK done */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x05;
            }
            else
            {
                /* Change status to check strip number */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x08;
            }

            break;
        }
        /* Wait Set ID ACK done */
        case 0x05:
        {
            if(LED_Gen2_Wait_ACK_Done() == 1U)
            {
                /* Check ACK */
                if(LED_Gen2_ACK_Count == 0U)
                {
                    /* No ACK, clear this dynamic ID */
                    LED_Gen2_Control_CMD_ID(CMD_CLEAN_ID, LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                    /* Change status to wait transfer done */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x08;
                }
                else
                {
                    /* Check ID */
                    LED_Gen2_Control_CMD_ID(CMD_CHECK_ID, LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                    /* Change status to wait ACK done */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x06;
                }
            }

            break;
        }
        /* Wait Check ID ACK done */
        case 0x06:
        {
            if(LED_Gen2_Wait_ACK_Done() == 1U)
            {
                /* Check ACK */
                if(LED_Gen2_ACK_Count == 1U)
                {
                    /* Add target ID */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID++;

                    /* Add strip count */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count++;

                    /* Change status to set next ID */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x04;
                }
                else
                {
                    /* Invalid, clean this dynamic ID */
                    LED_Gen2_Control_CMD_ID(CMD_CLEAN_ID, LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                    /* Change status to wait transfer done */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x07;
                }
            }

            break;
        }
        /* Wait clean target ID transfer done to set target ID again */
        case 0x07:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                /* Change status to set target ID again */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x04;
            }

            break;
        }
        /* Wait clean target ID transfer done to get LED number */
        case 0x08:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count > LED_GEN2_MAX_STRIP_COUNT)
                {
                    /* Disable LED Gen2 control */
                    LED_Gen2_Enable_Control(Gen2_Ctrl.Current_Port, FALSE);

                    /* Clear detected strip count */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count = 0;

                    /* Change status to finish detection */
                    /* Clear flag */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Flag = 0;

                    /* Change status to finish */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x00;
                }
                else
                {
                    /* Start from ID = 0x01 */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID = 1;

                    /* Change status to get LED number */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x09;

                    /* Clear total LED number count */
                    Total_LED_Gen2_Num = 0;
                }
            }

            break;
        }
        /* Get LED number of each strip */
        case 0x09:
        {
            /* Check target ID is not larger than strip count */
            if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID  < (LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count + 1U))
            {
                /* Get LED number of target ID strip */
                LED_Gen2_Get_LED_Number(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                /* Change status to wait ACK done */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x0A;
            }
            else
            {
                /* Change status to get fixed ID of each strip */
                /* Start from ID = 0x01 */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID = 1;

                /* Change status to get fixed ID of each strip */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x0B;
            }

            break;
        }
        /* Wait Get_LED_Number ACK done */
        case 0x0A:
        {
            if(LED_Gen2_Wait_ACK_Done() == 1U)
            {
                /* Check LED_Gen2_ACK_Count, the total max value is LED_GEN2_MAX_LED_NUMBER */
                if((Total_LED_Gen2_Num + LED_Gen2_ACK_Count) > LED_GEN2_MAX_LED_NUMBER)
                {
                    /* Total LED count exceeds maximum limit */
                    /* All ports revert to Gen1 mode, using the original LED_Mapping[port] settings for general control */
                    /* Disable LED Gen2 control */
                    LED_Gen2_Enable_Control(Gen2_Ctrl.Current_Port, FALSE);
                    /* Clear detected strip count */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count = 0;

                    /* Change status to finish detection */
                    /* Clear flag */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Flag = 0;

                    /* Change status to finish */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x00;

                    /* Record error code so the application can print the warning message */
                    LED_Gen2_Detect_Err_Code = DETECT_ERR_CODE_NUMOVERMAX;
                }
                else
                {
                    /* The number of LEDs did not exceed the maximum limit */
                    /* Normally enters Gen2 mode and operates */
                    /* Get LED number */
                    LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LED_Gen2_Setting[LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID].LED_Number = LED_Gen2_ACK_Count;

                    /* Add total LED number */
                    Total_LED_Gen2_Num += LED_Gen2_ACK_Count;
                }

                /* Add target ID */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID++;

                /* Change status to get LED number of next ID strip */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x09;
            }

            break;
        }
        /* Get fixed ID of each strip */
        case 0x0B:
        {
            /* Check target ID is not larger than strip count */
            if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID < (LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count + 1U))
            {
                /* Set SEL_CUR to SEL_LED_ID for feedback fixed ID */
                LED_Gen2_Set_SEL_CUR(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID, SEL_LED_ID);

                /* Change status to wait transfer done */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x0C;
            }
            else
            {
                /* Change status to finish detection */
                /* Clear flag */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Flag = 0;

                /* Change status to finish */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x00;

                /* Check detect result and get stored setting from default setting */
                if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count != 0U)
                {
                    uint8_t i;

                    /* Read out the setting from user setting */
                    for(i = 1U; i < ((uint32_t)LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count + 1U); i++)
                    {
                        /* Find setting */
                        if(u8SettingFlag == 0xFFU)
                        {
                            LED_Gen2_ReadStoredSetting(Gen2_Ctrl.Current_Port, i);
                        }
                        else
                        {
                            /* No exist setting, use default setting */
                            LED_Gen2_Default_Setting(Gen2_Ctrl.Current_Port, i);
                        }
                    }

                    /* Use_Gen2 */
                    /* Clear all ID if Use_Gen2 = 0 */
                    if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Use_Gen2 == 0U)
                    {
                        LED_Gen2_Control_CMD_ID(CMD_CLEAN_ID, 0x00);
                        while(*Gen2_Ctrl.fPDMA_Done == 0U)
                        {
                            /* Wait */
                        }

                        /* Clear LLSI interrupt count */
                        LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LLSI_INT_Count = 0;

                        /* Initial target port */
                        LLSI_Initial(Gen2_Ctrl.Current_Port);
                        PDMA_Initial(Gen2_Ctrl.Current_Port);
                    }

                    /* Sort sequence number by fixed ID */
                    uint32_t left = 0;
                    uint32_t right = LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count - 1U;
                    uint32_t shift = 0;
                    uint32_t Data_Pair[TOTAL_LED_AREA][2];
                    /* Initial sorting data */
                    uint32_t index;
                    for(index = 0; index < LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count; index++)
                    {
                        Data_Pair[index][0] = index + 1U;
                        Data_Pair[index][1] = LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LED_Gen2_Setting[index + 1U].Fixed_ID;
                    }
                    uint32_t temp0;
                    uint32_t temp1;
                    while(left < right)
                    {
                        for(index = left; index < right; index++)
                        {
                            if(Data_Pair[index][1] > Data_Pair[index + 1U][1])  // Swap larger ID to right
                            {
                                temp0 = Data_Pair[index][0];
                                temp1 = Data_Pair[index][1];
                                Data_Pair[index][0] = Data_Pair[index + 1U][0];
                                Data_Pair[index][1] = Data_Pair[index + 1U][1];
                                Data_Pair[index + 1U][0] = temp0;
                                Data_Pair[index + 1U][1] = temp1;
                                shift = index;
                            }
                        }
                        right = shift;
                        for(index = right; index > left; index--)
                        {
                            if(Data_Pair[index][1] < Data_Pair[index - 1U][1])  // Swap larger ID to right
                            {
                                temp0 = Data_Pair[index][0];
                                temp1 = Data_Pair[index][1];
                                Data_Pair[index][0] = Data_Pair[index - 1U][0];
                                Data_Pair[index][1] = Data_Pair[index - 1U][1];
                                Data_Pair[index - 1U][0] = temp0;
                                Data_Pair[index - 1U][1] = temp1;
                                shift = index;
                            }
                        }
                        left = shift;
                    }
                    for(index = 0; index < LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Strip_Count; index++)
                    {
                        LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LED_Gen2_Setting[Data_Pair[index][0]].Sequence = index;
                    }
                }
            }

            break;
        }
        /* Wait Set_SEL_CUR transfer done */
        case 0x0C:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                /* Get feedback */
                LED_Gen2_Get_Feedback(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                /* Change status to wait ACK done */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x0D;
            }

            break;
        }
        /* Wait feedback mode ACK done */
        case 0x0D:
        {
            if(LED_Gen2_Wait_ACK_Done() == 1U)
            {
                /* Get fixed ID from target strip  */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].LED_Gen2_Setting[LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID].Fixed_ID = LED_Gen2_Merge_Fixed_ID(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID);

                /* Set SEL_CUR to SEL_LED_CUR for feedback fixed ID */
                LED_Gen2_Set_SEL_CUR(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID, SEL_LED_CUR);

                /* Change status to wait transfer done */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x0E;
            }

            break;
        }
        /* Wait Set_SEL_CUR transfer done */
        case 0x0E:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                /* Add target ID */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_ID++;

                /* Change status to get fixed ID of next ID strip */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x0B;
            }

            break;
        }
        /* Clear LED data */
        case 0x20:
        {
            /* Clear LED data */
            if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].ClearData_Flag == 1U)
            {
                if(LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Use_Gen2 == (uint8_t)TRUE)
                {
                    /* Clear LED Gen1 data */
                    LLSI_Initial(Gen2_Ctrl.Current_Port);
                    PDMA_Initial(Gen2_Ctrl.Current_Port);
                    Clear_LED_Data(LED_Mapping[Gen2_Ctrl.Current_Port]);
                    LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);
                }
                else
                {
                    /* Clear LED Gen2 data */
                    LED_Gen2_Disable_Mode(Gen2_Ctrl.Current_Port);
                    LLSI_SET_PDMA_MODE(LLSI_Port_Mapping[Gen2_Ctrl.Current_Port]);
                }

                /* Clear flag */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].ClearData_Flag = 0;
            }

            /* Change status to enable/disable target port control LED Gen2 */
            LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x21;

            break;
        }

        /* Change target port enable/disable Gen2 */
        case 0x21:
        {
            if(*Gen2_Ctrl.fPDMA_Done == 1U)
            {
                /* Enable/Disable Gen2 */
                LED_Gen2_Enable_Control(Gen2_Ctrl.Current_Port, LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Use_Gen2);

                /* Change status to finish detection */
                /* Clear flag */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Flag = 0;

                /* Change status to finish */
                LED_Gen2_Port_Setting[Gen2_Ctrl.Current_Port].Control_Status = 0x00;
            }

            break;
        }
        default:
        {
            break;
        }
    }
}

/**
  * @brief  Initialize LLSI and PDMA for Gen2 LED control.
  * @param[in]  target_port The target port number.
  * @return None
  * @details This function configures LLSI and PDMA descriptor tables for Gen2 LED data transfer.
  */
void LED_Gen2_LLSI_PDMA_Init(uint8_t target_port)
{
    uint8_t i;
    uint32_t max_desc_count;

    /* Disable reset command function */
    LLSI_DISABLE_RESET_COMMAND(LLSI_Port_Mapping[target_port]);

    /* Change LLSI_PERIOD and LLSI_DUTY setting */
    LLSI_Port_Mapping[target_port]->PERIOD = Setup_LLSI_PERIOD_DUTY[0];
    LLSI_Port_Mapping[target_port]->DUTY = Setup_LLSI_PERIOD_DUTY[1];

    /* Disable reset command done interrupt */
    LLSI_DisableInt((LLSI_T *)LLSI_Port_Mapping[target_port], LLSI_FEND_INT_MASK);

    /* Enable frame done interrupt */
    LLSI_EnableInt((LLSI_T *)LLSI_Port_Mapping[target_port], LLSI_FEND_INT_MASK);

    /* Point to first PDMA descriptor */
    PDMA->DSCT[target_port].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][0] - (PDMA->SCATBA);

    max_desc_count = LED_GEN2_MAX_STRIP_COUNT * LED_Gen2_PDMA_DESC_NUM;

    /* Even descriptor table configuration */
    for(i = 0; i < max_desc_count; i += 2U)
    {
        /* Configure next descriptor table address */
        LED_Gen2_PDMA_DESC[target_port][i].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][i + 1U] - (PDMA->SCATBA); /* next descriptor table is table i+1 */
    }

    /* Odd descriptor table configuration */
    for(i = 1U; i < (max_desc_count - 1U); i += 2U)
    {
        /* Configure next descriptor table address */
        LED_Gen2_PDMA_DESC[target_port][i].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][i + 1U] - (PDMA->SCATBA); /* next descriptor table is table i+1 */
    }

    /* Last descriptor table configuration */
    /* Configure next descriptor table address */
    LED_Gen2_PDMA_DESC[target_port][max_desc_count - 1U].NEXT = 0; /* No next operation table. No effect in basic mode */

    /* Change PDMA setting */
    PDMA_SetTransferMode(target_port, PDMA_LLSI0 + target_port, TRUE, 0);    // PDMA_LLSI0 = 36
    PDMA->DSCT[target_port].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][0] - (PDMA->SCATBA);

    /* Set GPIO to input mode */
    LED_LLSI_IO_Setting[target_port].IO_Port->SMTEN |= LED_LLSI_IO_Setting[target_port].IO_Bit;
    GPIO_SetMode(LED_LLSI_IO_Setting[target_port].IO_Port,
                 LED_LLSI_IO_Setting[target_port].IO_Bit,
                 GPIO_MODE_INPUT);

    /* Enable GPIO NVIC interrupt to get ACK pulse */
    NVIC_EnableIRQ(LED_LLSI_IO_Setting[target_port].IO_IRQn);

    /* Change interrupt priority to normal */
    NVIC_SetPriority(LED_LLSI_IO_Setting[target_port].IO_IRQn, INT_PRIORITY_NORMAL);
}

/**
  * @brief  Initialize Gen2 LED port settings to default values.
  * @param[in]  target_port The target port number.
  * @return None
  * @details This function initializes all Gen2 LED settings for the specified port.
  */
void LED_Gen2_Initial_Setting(uint8_t target_port)
{
    uint8_t i;

    /* Initial default setting */
    /* LED_Gen2_Setting_T */
    LED_Gen2_Port_Setting[target_port].Control_Flag = 0;
    LED_Gen2_Port_Setting[target_port].Control_Status = 0;
    LED_Gen2_Port_Setting[target_port].Control_ID = 0;
    LED_Gen2_Port_Setting[target_port].Strip_Count = 0;
    LED_Gen2_Port_Setting[target_port].Use_Gen2 = 0;
    LED_Gen2_Port_Setting[target_port].LLSI_INT_Count = 0;

    /* Initial offset start address */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[0].LEDSetting.LED_Offset = 0;

    /* LED_Gen2_Strip_T */
    for(i = 1U; i < (LED_GEN2_MAX_STRIP_COUNT + 1U); i++)
    {
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].Fixed_ID = 0xFFFFFFFFUL;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LED_Number = 0;

        /* LED_Setting_T */
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.TimeCounter = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.AP_Sync = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LEDNum = LED_GEN2_DEFAULT_LED_NUMBER;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LightingMode = 0x0A;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Color_R = 255;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Color_G = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Color_B = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Brightness = 0xFF;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Speed = 0xD7;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Direction = Dir_Forward;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Type = Type_GRB;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.fPDMA_Done = 1;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.RandomFlag = 1;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Random = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Mode_FUNC = FUNC_Rainbow;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Data = LED_Data_Array_Mapping[target_port];
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Main_Volume = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Left_Volume = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Right_Volume = 0;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Music_Action = Music_POP;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LLSI_Num = target_port;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Array_Size = target_port;
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.ColorIndex = eColorRed;

        /* Offset */
        uint32_t byte_size = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i - 1U].LEDSetting.LEDNum * 3U;
        if((byte_size % 4U) != 0U)
        {
            byte_size = ((byte_size / 4U) + 1U) * 4U;
        }
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Offset = (LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i - 1U].LEDSetting.LED_Offset)
                + byte_size;
    }
}

/**
  * @brief  Set default LED effect settings for a Gen2 strip.
  * @param[in]  target_port The target port number.
  * @param[in]  id The strip ID.
  * @return None
  * @details This function sets default lighting mode and color parameters for the specified strip.
  */
void LED_Gen2_Default_Setting(uint8_t target_port, uint8_t id)
{
    /* AP_Sync, LED_Nums, LightingMode */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.AP_Sync = 0;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LEDNum = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LED_Number;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LightingMode = 0x0A;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Mode_FUNC = FUNC_Rainbow;

    /* Color_R, Color_G, Color_B, Brightness */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Color_R = 255;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Color_G = 0;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Color_B = 0;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Brightness = 0xFF;

    /* Speed, Direction, LED_Type */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Speed = 0xD7;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Direction = Dir_Forward;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LED_Type = Type_GRB;

    /* Offset */
    uint32_t byte_size = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id - 1U].LEDSetting.LEDNum * 3U;
    if((byte_size % 4U) != 0U)
    {
        byte_size = ((byte_size / 4U) + 1U) * 4U;
    }
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LED_Offset = (LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id - 1U].LEDSetting.LED_Offset)
            + byte_size;
}

/**
  * @brief  Set the user LED effect parameters.
  * @param[in]  LightingMode The lighting mode index.
  * @param[in]  Color_R Red color value.
  * @param[in]  Color_G Green color value.
  * @param[in]  Color_B Blue color value.
  * @param[in]  Brightness Brightness value.
  * @return None
  * @details This function updates the user LED setting with specified lighting parameters.
  */
void LED_Effect_Setting(uint8_t LightingMode, uint8_t Color_R, uint8_t Color_G, uint8_t Color_B, uint8_t Brightness)
{
    u8SettingFlag = (uint8_t)0xFFU;

    /* LightingMode */
    User_LEDSetting.LightingMode = LightingMode;
    User_LEDSetting.Mode_FUNC = Gen2Mode_Function[User_LEDSetting.LightingMode];

    /* Color_R, Color_G, Color_B, Brightness */
    User_LEDSetting.Color_R = Color_R;
    User_LEDSetting.Color_G = Color_G;
    User_LEDSetting.Color_B = Color_B;
    User_LEDSetting.Brightness = Brightness;
}

/**
  * @brief  Read stored settings and apply to a Gen2 strip.
  * @param[in]  target_port The target port number.
  * @param[in]  id The strip ID.
  * @return None
  * @details This function reads the stored user LED settings and applies them to the specified strip.
  */
void LED_Gen2_ReadStoredSetting(uint8_t target_port, uint8_t id)
{
    /* AP_Sync, LED_Nums, LightingMode */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.AP_Sync = 0;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LEDNum = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LED_Number;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LightingMode = User_LEDSetting.LightingMode;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Mode_FUNC = User_LEDSetting.Mode_FUNC;

    /* Color_R, Color_G, Color_B, Brightness */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Color_R = User_LEDSetting.Color_R;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Color_G = User_LEDSetting.Color_G;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Color_B = User_LEDSetting.Color_B;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Brightness = User_LEDSetting.Brightness;

    /* Speed, Direction, LED_Type */
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Speed = 0xD7;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.Direction = Dir_Forward;
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LED_Type = Type_GRB;

    /* Offset */
    uint32_t byte_size = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id - 1U].LEDSetting.LEDNum * 3U;
    if((byte_size % 4U) != 0U)
    {
        byte_size = ((byte_size / 4U) + 1U) * 4U;
    }
    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id].LEDSetting.LED_Offset = (LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[id - 1U].LEDSetting.LED_Offset)
            + byte_size;
}

/**
  * @brief  Apply LED settings from a configuration buffer.
  * @param[in]  target_port The target port number.
  * @param[in]  setting Pointer to the setting data buffer.
  * @return None
  * @details This function parses and applies LED settings from the provided buffer.
  */
void LED_Gen2_Set_Setting(uint8_t target_port, const uint8_t *setting)
{
    uint8_t i;
    uint8_t counter = 0U;
    const uint8_t *current_setting;

    do
    {
        uint32_t id;

        current_setting = &setting[16U * counter];
        /* Check fixed ID is valid nor not */
        id = (uint32_t)(((uint32_t)current_setting[12U]) |
                        ((uint32_t)current_setting[13U] <<  8U) |
                        ((uint32_t)current_setting[14U] << 16U) |
                        ((uint32_t)current_setting[15U] << 24U));
        if(id == 0xFFFFFFFFUL)
        {
            break;
        }
        else
        {
            /* Check fixed ID to current strip */
            for(i = 1U; i < (LED_GEN2_MAX_STRIP_COUNT + 1U); i++)
            {
                if(LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].Fixed_ID == id)
                {
                    /* LED_Nums, LED_Type, Direction, AP_Sync,  */
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LEDNum = (current_setting[0U] | (current_setting[1U] << 8U));
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Type = current_setting[2U]; // Fixed GRB type in default
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Direction = current_setting[3U];
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.AP_Sync = current_setting[4U];

                    /* LightingMode, Color_R, Color_G, Color_B, Brightness, Speed */
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LightingMode = current_setting[5U];
                    if(LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LightingMode >= LED_MODE_COUNT)
                    {
                        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LightingMode = 0;
                    }
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Mode_FUNC = (LED_FUNC)Mode_Function[LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LightingMode];
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Color_R = current_setting[6U];
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Color_G = current_setting[7U];
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Color_B = current_setting[8U];
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Brightness = current_setting[9U];
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Speed = current_setting[10U];

                    /* Offset */
                    uint32_t byte_size = LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i - 1U].LEDSetting.LEDNum * 3U;
                    if((byte_size % 4U) != 0U)
                    {
                        byte_size = ((byte_size / 4U) + 1U) * 4U;
                    }
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.LED_Offset = (LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i - 1U].LEDSetting.LED_Offset)
                            + byte_size;

                    /* Reset Timer */
                    LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.TimeCounter = 0;
                }
            }
        }
        counter++;
    }
    while(1);
}

/**
  * @brief  Execute Gen2 LED control for the specified port.
  * @param[in]  target_port The target port number.
  * @return None
  * @details This function calculates LED data for all strips and transfers via PDMA.
  */
void LED_Gen2_Control(uint8_t target_port)
{
    uint32_t i;

    /* Prepare data */
    for(i = 1U; i < (LED_Gen2_Port_Setting[target_port].Strip_Count + 1U); i++)
    {
        /* Calculate LED data */
        LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting.Mode_FUNC(&LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting);
    }

    /* Send out command and LED data */
    LED_Gen2_Transfer_Data(target_port);
}

/**
  * @brief  Disable Gen2 LED mode and turn off all LEDs.
  * @param[in]  target_port The target port number.
  * @return None
  * @details This function turns off all LEDs on the specified Gen2 port.
  */
void LED_Gen2_Disable_Mode(uint8_t target_port)
{
    uint32_t i;

    /* Prepare data */
    for(i = 1U; i < (LED_Gen2_Port_Setting[target_port].Strip_Count + 1U); i++)
    {
        /* Calculate LED data */
        FUNC_Off(&LED_Gen2_Port_Setting[target_port].LED_Gen2_Setting[i].LEDSetting);
    }

    /* Send out command and LED data */
    LED_Gen2_Transfer_Data(target_port);
}

/**
  * @brief  Enable or disable Gen2 LED control for the specified port.
  * @param[in]  target_port The target port number.
  * @param[in]  enable Set TRUE to enable, FALSE to disable Gen2 control.
  * @return None
  * @details This function enables or disables Gen2 LED control and initializes or
  *          resets the LLSI/PDMA configuration accordingly.
  */
void LED_Gen2_Enable_Control(uint8_t target_port, uint8_t enable)
{
    /* Enable LED Gen2 control */
    if(enable == (uint8_t)TRUE)
    {
        if(LED_Gen2_Port_Setting[target_port].Strip_Count != 0U)
        {
            /* Use LED Gen2 */
            LED_Gen2_Port_Setting[target_port].Use_Gen2 = TRUE;

            /* Initial LED Gen2 Setting */
            LED_Gen2_LLSI_PDMA_Init(target_port);
        }
        else
        {
            /* Disable LED Gen2 */
            LED_Gen2_Port_Setting[target_port].Use_Gen2 = FALSE;
        }
    }
    else
    {
        /* Use LED Gen1 */
        LED_Gen2_Port_Setting[target_port].Use_Gen2 = FALSE;

        /* Clean all ID */
        LED_Gen2_Set_Ctrl_Setting(target_port);
        LED_Gen2_Control_CMD_ID(CMD_CLEAN_ID, 0x00);
        while(*Gen2_Ctrl.fPDMA_Done == 0U)
        {
            /* Wait */
        }

        /* Clear LLSI interrupt count */
        LED_Gen2_Port_Setting[target_port].LLSI_INT_Count = 0;

        /* Initial target port */
        LLSI_Initial(target_port);
        PDMA_Initial(target_port);
    }
}

/**
  * @brief  Handle Gen2 LED capture rising edge event.
  * @return None
  * @details This function resets the timer/BPWM counter on a rising edge for pulse width measurement.
  */
void LED_Gen2_Capture_Rising(void)
{
#if (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_TIMER)
    /* Get Pulse Response, Reset Timer to Count Pulse Width */
    CAPTURE_TIMER->CNT = 0;
#elif (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_BPWM)
    /* Get Pulse Response, Reset BPWM to Count Pulse Width */
    CAPTURE_BPWM->CNTCLR = BPWM_CNTCLR_CNTCLR0_Msk;
#endif
}

/**
  * @brief  Handle Gen2 LED capture falling edge event.
  * @return None
  * @details This function reads the timer/BPWM counter value on a falling edge to measure pulse width.
  */
void LED_Gen2_Capture_Falling(void)
{
#if (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_TIMER)
    /* Get Timer Count */
    LED_Gen2_ACK_Width[LED_Gen2_ACK_Count++] = TIMER0->CNT;

    if(LED_Gen2_One_ACK_Flag)
    {
        /* Stop Timer */
        TIMER_Stop(CAPTURE_TIMER);
        LED_Gen2_ACK_Done_Flag = 1;
    }
    else
    {
        /* Reset Timer */
        CAPTURE_TIMER->CNT = 0;
    }
#elif (LED_GEN2_CAPTURE_SOURCE == LED_GEN2_CAPTURE_BPWM)
    /* Get BPWM Count */
    LED_Gen2_ACK_Width[LED_Gen2_ACK_Count] = (uint8_t)(CAPTURE_BPWM->CNT & BPWM_CNT_CNT_Msk);
    LED_Gen2_ACK_Count++;

    if(LED_Gen2_One_ACK_Flag)
    {
        /* Stop BPWM */
        BPWM_ForceStop(CAPTURE_BPWM, (uint32_t)0U);
        CAPTURE_BPWM->CNTCLR = BPWM_CNTCLR_CNTCLR0_Msk;
        LED_Gen2_ACK_Done_Flag = 1;
    }
    else
    {
        /* Reset BPWM */
        CAPTURE_BPWM->CNTCLR = BPWM_CNTCLR_CNTCLR0_Msk;
    }
#endif
}

/**
  * @brief  GPAB IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the GPAB GPIO interrupt handler. It handles the GPIO
  *          interrupt flags for LLSI channels 0, 1, 4, and 5. For each
  *          channel, it clears the interrupt flag and calls the corresponding
  *          capture function based on the edge trigger type. It includes:
  *            - LLSI0: LED_LLSI_IO_Setting[0]
  *            - LLSI1: LED_LLSI_IO_Setting[1]
  *            - LLSI4: LED_LLSI_IO_Setting[4]
  *            - LLSI5: LED_LLSI_IO_Setting[5]
  * @note  The GPIO interrupt flag must be cleared before checking the edge
  *        trigger type to prevent re-triggering of the interrupt.
  */
void GPAB_IRQHandler(void)
{
    /* LLSI0 */
    if(GPIO_GET_INT_FLAG(LED_LLSI_IO_Setting[0].IO_Port, LED_LLSI_IO_Setting[0].IO_Bit))
    {
        GPIO_CLR_INT_FLAG(LED_LLSI_IO_Setting[0].IO_Port, LED_LLSI_IO_Setting[0].IO_Bit);

        /* Rising Edge Trigger */
        if(*((volatile uint32_t *)(GPIO_PIN_DATA_BASE + LED_LLSI_IO_Setting[0].IO_PDIO_OFFSET)))
        {
            LED_Gen2_Capture_Rising();
        }
        /* Falling Edge Trigger */
        else
        {
            LED_Gen2_Capture_Falling();
        }
    }

    /* LLSI1 */
    if(GPIO_GET_INT_FLAG(LED_LLSI_IO_Setting[1].IO_Port, LED_LLSI_IO_Setting[1].IO_Bit))
    {
        GPIO_CLR_INT_FLAG(LED_LLSI_IO_Setting[1].IO_Port, LED_LLSI_IO_Setting[1].IO_Bit);

        /* Rising Edge Trigger */
        if(*((volatile uint32_t *)(GPIO_PIN_DATA_BASE + LED_LLSI_IO_Setting[1].IO_PDIO_OFFSET)))
        {
            LED_Gen2_Capture_Rising();
        }
        /* Falling Edge Trigger */
        else
        {
            LED_Gen2_Capture_Falling();
        }
    }

    /* LLSI4 */
    if(GPIO_GET_INT_FLAG(LED_LLSI_IO_Setting[4].IO_Port, LED_LLSI_IO_Setting[4].IO_Bit))
    {
        GPIO_CLR_INT_FLAG(LED_LLSI_IO_Setting[4].IO_Port, LED_LLSI_IO_Setting[4].IO_Bit);

        /* Rising Edge Trigger */
        if(*((volatile uint32_t *)(GPIO_PIN_DATA_BASE + LED_LLSI_IO_Setting[4].IO_PDIO_OFFSET)))
        {
            LED_Gen2_Capture_Rising();
        }
        /* Falling Edge Trigger */
        else
        {
            LED_Gen2_Capture_Falling();
        }
    }

    /* LLSI5 */
    if(GPIO_GET_INT_FLAG(LED_LLSI_IO_Setting[5].IO_Port, LED_LLSI_IO_Setting[5].IO_Bit))
    {
        GPIO_CLR_INT_FLAG(LED_LLSI_IO_Setting[5].IO_Port, LED_LLSI_IO_Setting[5].IO_Bit);

        /* Rising Edge Trigger */
        if(*((volatile uint32_t *)(GPIO_PIN_DATA_BASE + LED_LLSI_IO_Setting[5].IO_PDIO_OFFSET)))
        {
            LED_Gen2_Capture_Rising();
        }
        /* Falling Edge Trigger */
        else
        {
            LED_Gen2_Capture_Falling();
        }
    }
}

/**
  * @brief  GPCDF IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the GPCDF GPIO interrupt handler. It handles the GPIO
  *          interrupt flags for LLSI channels 2, and 3. For each channel,
  *          it clears the interrupt flag and calls the corresponding capture
  *          function based on the edge trigger type. It includes:
  *            - LLSI2: LED_LLSI_IO_Setting[2]
  *            - LLSI3: LED_LLSI_IO_Setting[3]
  * @note  The GPIO interrupt flag must be cleared before checking the edge
  *        trigger type to prevent re-triggering of the interrupt.
  */
void GPCDF_IRQHandler(void)
{
    /* LLSI2 */
    if(GPIO_GET_INT_FLAG(LED_LLSI_IO_Setting[2].IO_Port, LED_LLSI_IO_Setting[2].IO_Bit))
    {
        GPIO_CLR_INT_FLAG(LED_LLSI_IO_Setting[2].IO_Port, LED_LLSI_IO_Setting[2].IO_Bit);

        /* Rising Edge Trigger */
        if(*((volatile uint32_t *)(GPIO_PIN_DATA_BASE + LED_LLSI_IO_Setting[2].IO_PDIO_OFFSET)))
        {
            LED_Gen2_Capture_Rising();
        }
        /* Falling Edge Trigger */
        else
        {
            LED_Gen2_Capture_Falling();
        }
    }

    /* LLSI3 */
    if(GPIO_GET_INT_FLAG(LED_LLSI_IO_Setting[3].IO_Port, LED_LLSI_IO_Setting[3].IO_Bit))
    {
        GPIO_CLR_INT_FLAG(LED_LLSI_IO_Setting[3].IO_Port, LED_LLSI_IO_Setting[3].IO_Bit);

        /* Rising Edge Trigger */
        if(*((volatile uint32_t *)(GPIO_PIN_DATA_BASE + LED_LLSI_IO_Setting[3].IO_PDIO_OFFSET)))
        {
            LED_Gen2_Capture_Rising();
        }
        /* Falling Edge Trigger */
        else
        {
            LED_Gen2_Capture_Falling();
        }
    }
}

/*@}*/ /* end of group LED_Gen2_Control_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group LED_Gen2_Control_Driver */

/*@}*/ /* end of group LLSI_Y_Cable_Library_Driver */
