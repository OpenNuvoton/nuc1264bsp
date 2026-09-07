/**************************************************************************//**
 * @file     led_control.c
 * @version  V3.00
 * @brief    Control LED lighting effects sample file.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2026 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#include <stdlib.h>
#include "NuMicro.h"
#include "global_variable.h"
#include "hdiv.h"
#include "led_control.h"
#include "led_gen2_control.h"

/* Interrupt service routines are invoked by the vector table only, so they are not
   exported through a header file. These declarations make a compatible declaration
   visible at the point of definition (MISRA C:2012 Rule 8.4). */
void LLSI0_IRQHandler(void);
void LLSI1_IRQHandler(void);
void LLSI2_IRQHandler(void);
void LLSI3_IRQHandler(void);
void LLSI4_IRQHandler(void);
void LLSI5_IRQHandler(void);

/** @addtogroup LLSI_Y_Cable_Library_Driver LLSI Y-cable Library Driver
  @{
*/

/** @addtogroup LED_Control_Driver LED Control Driver
  @{
*/

/** @addtogroup LED_Control_EXPORTED_FUNCTIONS LED Control Exported Functions
  @{
*/

/** @cond HIDDEN_SYMBOLS */
uint32_t TimeCounterFrameUpdate = 0;
uint8_t LED_Frame_Update_flag = 0;

void * const Mode_Function[LED_MODE_COUNT] = {FUNC_Off, FUNC_Static, FUNC_Breathing, FUNC_Strobe, FUNC_Cycling,
                                              FUNC_Random, FUNC_Music, FUNC_Wave, FUNC_Spring, FUNC_Water,
                                              FUNC_Rainbow
                                             };

/* Initial Serial LED Data Array */
__attribute__((aligned(4))) uint8_t StripALEDData[LED_STRIPA_LEN];
__attribute__((aligned(4))) uint8_t StripBLEDData[LED_STRIPB_LEN];
__attribute__((aligned(4))) uint8_t FAN1LEDData[LED_FAN1LED_LEN];
__attribute__((aligned(4))) uint8_t FAN2LEDData[LED_FAN2LED_LEN];
__attribute__((aligned(4))) uint8_t FAN3LEDData[LED_FAN3LED_LEN];
__attribute__((aligned(4))) uint8_t FAN4LEDData[LED_FAN4LED_LEN];
uint8_t *LED_Data_Array_Mapping[TOTAL_LED_AREA] =
{
    StripALEDData, StripBLEDData,
    FAN1LEDData, FAN2LEDData, FAN3LEDData, FAN4LEDData
};
const uint32_t LED_Data_Array_Size[TOTAL_LED_AREA] =
{
    LED_STRIPA_LEN, LED_STRIPB_LEN,
    LED_FAN1LED_LEN, LED_FAN2LED_LEN, LED_FAN3LED_LEN, LED_FAN4LED_LEN
};

/* Initial Strip1 Setting */
__attribute__((aligned(4))) volatile LED_Setting_T StripA_LEDSetting = {0, 0, cStripA_LED, 1, 255, 0, 0, 0xFF, 0, (uint8_t)Dir_Forward, (uint8_t)Type_GRB,
                                                                        1, 1, 0, FUNC_Static, StripALEDData, 0, 0, 0, (uint8_t)Music_POP, cStripA_LED * 3U, 0, (uint8_t)eColorRed, 0
                                                                       };
/* Initial Strip2 Setting */
__attribute__((aligned(4))) volatile LED_Setting_T StripB_LEDSetting = {0, 0, cStripB_LED, 1, 255, 0, 0, 0xFF, 0, (uint8_t)Dir_Forward, (uint8_t)Type_GRB,
                                                                        1, 1, 0, FUNC_Static, StripBLEDData, 0, 0, 0, (uint8_t)Music_POP, cStripB_LED * 3U, 1, (uint8_t)eColorRed, 0
                                                                       };
/* Initial Strip3 Setting */
__attribute__((aligned(4))) volatile LED_Setting_T FAN1_LEDSetting = {0, 0, cFAN1_LED, 1, 255, 0, 0, 0xFF, 0, (uint8_t)Dir_Forward, (uint8_t)Type_GRB,
                                                                      1, 1, 0, FUNC_Static, FAN1LEDData, 0, 0, 0, (uint8_t)Music_POP, cFAN1_LED * 3U, 2, (uint8_t)eColorRed, 0
                                                                     };
/* Initial Strip4 Setting */
__attribute__((aligned(4))) volatile LED_Setting_T FAN2_LEDSetting = {0, 0, cFAN2_LED, 1, 255, 0, 0, 0xFF, 0, (uint8_t)Dir_Forward, (uint8_t)Type_GRB,
                                                                      1, 1, 0, FUNC_Static, FAN2LEDData, 0, 0, 0, (uint8_t)Music_POP, cFAN2_LED * 3U, 3, (uint8_t)eColorRed, 0
                                                                     };
/* Initial Strip5 Setting */
__attribute__((aligned(4))) volatile LED_Setting_T FAN3_LEDSetting = {0, 0, cFAN3_LED, 1, 255, 0, 0, 0xFF, 0, (uint8_t)Dir_Forward, (uint8_t)Type_GRB,
                                                                      1, 1, 0, FUNC_Static, FAN3LEDData, 0, 0, 0, (uint8_t)Music_POP, cFAN3_LED * 3U, 4, (uint8_t)eColorRed, 0
                                                                     };
/* Initial Strip6 Setting */
__attribute__((aligned(4))) volatile LED_Setting_T FAN4_LEDSetting = {0, 0, cFAN4_LED, 1, 255, 0, 0, 0xFF, 0, (uint8_t)Dir_Forward, (uint8_t)Type_GRB,
                                                                      1, 1, 0, FUNC_Static, FAN4LEDData, 0, 0, 0, (uint8_t)Music_POP, cFAN4_LED * 3U, 5, (uint8_t)eColorRed, 0
                                                                     };

volatile LLSI_T *LLSI_Port_Mapping[TOTAL_LED_AREA] = {LLSI0, LLSI1, LLSI2, LLSI3, LLSI4, LLSI5};                         // The sequence should match to number of LLSI_Num

/* LLSI port GPIO setting table */
const LED_LLSI_IO_SETTING LED_LLSI_IO_Setting[TOTAL_LED_AREA] =
{
    {PB, 15, BIT15, GPAB_IRQn,  0x3C /* SYS->GPB_MFPH */, 0x7C, SYS_GPB_MFPH_PB15MFP_Msk, SYS_GPB_MFPH_PB15MFP_LLSI0_OUT},
    {PB, 14, BIT14, GPAB_IRQn,  0x3C /* SYS->GPB_MFPH */, 0x78, SYS_GPB_MFPH_PB14MFP_Msk, SYS_GPB_MFPH_PB14MFP_LLSI1_OUT},
    {PC, 3,  BIT3,  GPCDF_IRQn, 0x40 /* SYS->GPC_MFPL */, 0x8C, SYS_GPC_MFPL_PC3MFP_Msk,  SYS_GPC_MFPL_PC3MFP_LLSI2_OUT},
    {PC, 2,  BIT2,  GPCDF_IRQn, 0x40 /* SYS->GPC_MFPL */, 0x88, SYS_GPC_MFPL_PC2MFP_Msk,  SYS_GPC_MFPL_PC2MFP_LLSI3_OUT},
    {PB, 5,  BIT5,  GPAB_IRQn,  0x38 /* SYS->GPB_MFPL */, 0x54, SYS_GPB_MFPL_PB5MFP_Msk,  SYS_GPB_MFPL_PB5MFP_LLSI4_OUT},
    {PB, 4,  BIT4,  GPAB_IRQn,  0x38 /* SYS->GPB_MFPL */, 0x50, SYS_GPB_MFPL_PB4MFP_Msk,  SYS_GPB_MFPL_PB4MFP_LLSI5_OUT}
};

volatile LED_Setting_T *LED_Mapping[TOTAL_LED_AREA] = {&StripA_LEDSetting, &StripB_LEDSetting, &FAN1_LEDSetting, &FAN2_LEDSetting, &FAN3_LEDSetting,
                                                       &FAN4_LEDSetting
                                                      };    // The sequence should match to number of LLSI_Num

volatile LED_Setting_T *PDMA_Mapping[TOTAL_LED_AREA] = {&StripA_LEDSetting, &StripB_LEDSetting, &FAN1_LEDSetting, &FAN2_LEDSetting, &FAN3_LEDSetting,
                                                        &FAN4_LEDSetting
                                                       };    // The sequence should match to number of LLSI_Num

#define BreathingArraySize 150U

/* Number of LED for each mode */
#define cMeteor_LED 4U

#define RainbowSize 8U
static const uint8_t RainbowColor[RainbowSize][3]    // (R, G, B)
= {{255,   0,   0},   // Red
   {255,  85,   0},   // Orange
   {255, 255,   0},   // Yellow
   {  0, 255,   0},   // Green
   {  0, 127, 255},   // Cyan
   {  0,   0, 255},   // Blue
   {127,   0, 255},   // Indigo
   {255,   0, 255}    // Purple
};
/** @endcond HIDDEN_SYMBOLS */

/**
  * @brief  Read a 32-bit value from the specified address.
  * @param[in]  addr The address to read from.
  * @return The 32-bit value read from the specified address.
  * @details This function performs a volatile 32-bit read from the specified
  *          memory-mapped I/O address to prevent compiler optimization.
  */
static inline uint32_t io_read(uint32_t addr)
{
    return *(volatile uint32_t *)addr;
}

/**
  * @brief  Write a 32-bit value to the specified address.
  * @param[in]  addr The address to write to.
  * @param[in]  val  The 32-bit value to write to the specified address.
  * @return None
  * @details This function performs a volatile 32-bit write to the specified
  *          memory-mapped I/O address to prevent compiler optimization.
  */
static inline void io_write(uint32_t addr, uint32_t val)
{
    *(volatile uint32_t *)addr = val;
}

/**
  * @brief  Initialize LLSI module for the specified port.
  * @param[in]  port The LLSI port number to initialize.
  * @return None
  * @details This function configures the LLSI module clock, GPIO multi-function pin,
  *          timing parameters, and enables the reset command interrupt.
  */
void LLSI_Initial(uint8_t port)
{
    uint32_t module;
    const int32_t LLSI_IRQn = (int32_t)LLSI0_IRQn + (int32_t)port;
    S_LLSI_CONFIG_T sConfig;
    static const uint32_t LLSI_MODULES[TOTAL_LED_AREA] =
    {
        LLSI0_MODULE,
        LLSI1_MODULE,
        LLSI2_MODULE,
        LLSI3_MODULE,
        LLSI4_MODULE,
        LLSI5_MODULE,
    };
    uint32_t io_addr;
    uint32_t io_val;
    uint32_t io_shift;
    uint32_t io_mask;

    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Enable module clock */
    module = LLSI_MODULES[port];
    CLK_EnableModuleClock(module);

    /*---------------------------------------------------------------------------------------------------------*/
    /* Init I/O Multi-function                                                                                 */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Set LLSI multi-function pin */
    io_addr = SYS_BASE + LED_LLSI_IO_Setting[port].IO_MFP_OFFSET;
    io_shift = (LED_LLSI_IO_Setting[port].IO_Number * 4U) & 15U;
    io_mask = (uint32_t)0xFU << io_shift;
    io_val = io_read(io_addr);
    io_val &= ~io_mask;
    io_val |= LED_LLSI_IO_Setting[port].IO_LLSI_MSK;
    io_write(io_addr, io_val);

    /* Set LLSI configuration */
    sConfig.u32LLSIMode = LLSI_MODE_SW;
    sConfig.u32OutputFormat = LLSI_FORMAT_GRB;
    sConfig.sTimeInfo.u32BusClock = HCLK_CLK;
    sConfig.sTimeInfo.u32TransferTimeNsec = 1200U;
    sConfig.sTimeInfo.u32T0HTimeNsec = 300U;
    sConfig.sTimeInfo.u32T1HTimeNsec = 900U;
    sConfig.sTimeInfo.u32ResetTimeNsec = 50000U;
    sConfig.u32PCNT = LED_Mapping[port]->LEDNum;
    sConfig.u32IDOS = LLSI_IDLE_LOW;
    LLSI_Open((LLSI_T *)LLSI_Port_Mapping[port], (uint32_t)&sConfig, (uint32_t)NULL,
              (uint32_t)NULL, (uint32_t)NULL, (uint32_t)NULL, (uint32_t)NULL, (uint32_t)NULL,
              (uint32_t)NULL, (uint32_t)NULL);

    /* Set LLSI RGB format */
    if(PDMA_Mapping[port]->LED_Type == (uint8_t)Type_RGB)
    {
        LLSI_SET_RGB_FORMAT((LLSI_T *)(APB1_BASE + (0x100000UL * (PDMA_Mapping[port]->LLSI_Num % 2U)) + 0x54000UL + (0x200UL * (PDMA_Mapping[port]->LLSI_Num / 2U))));
    }

    /* Enable reset command function */
    LLSI_ENABLE_RESET_COMMAND(LLSI_Port_Mapping[port]);

    /* Enable Reset command interrupt */
    LLSI_EnableInt((LLSI_T *)LLSI_Port_Mapping[port], LLSI_RSTC_INT_MASK);

    /* Enable NVIC for LLSI */
    NVIC_EnableIRQ((IRQn_Type)LLSI_IRQn);

    /* Change interrupt priority to normal */
    NVIC_SetPriority((IRQn_Type)LLSI_IRQn, INT_PRIORITY_HIGH);

    /* Lock protected registers */
    SYS_LockReg();
}

/**
  * @brief  Initialize PDMA for the specified LLSI port.
  * @param[in]  port The LLSI port number for PDMA configuration.
  * @return None
  * @details This function opens the PDMA channel and configures the transfer settings
  *          for LED data transmission.
  */
void PDMA_Initial(uint8_t port)
{
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Open Channel */
    PDMA_Open(1UL << port);

    /* PDMA Setting for LLSI */
    /* Transfer type is single transfer */
    PDMA_SetBurstType(port, PDMA_REQ_SINGLE, 0);

    /* Set source address, destination address */
    PDMA_SetTransferAddr(port, (uint32_t)LED_Mapping[port]->LED_Data, PDMA_SAR_INC, (uint32_t) & (LLSI_Port_Mapping[port]->DATA), PDMA_DAR_FIX);

    /* Lock protected registers */
    SYS_LockReg();
}

/**
  * @brief  Handle LLSI underflow event for the specified port.
  * @param[in]  target_port The LLSI port number that triggered underflow.
  * @return None
  * @details This function handles LLSI underflow by disabling LLSI, resetting PDMA,
  *          and re-initializing the transfer settings.
  */
void LLSI_Underflow_Handler(uint8_t target_port)
{
    LLSI_T * target_LLSI = (LLSI_T *)(LLSI0_BASE + (0x100000UL * ((uint32_t)target_port & 0x1U)) + (0x200UL * ((uint32_t)target_port >> 1U)));

    /* Check underflow flag */
    if((target_LLSI->STATUS & LLSI_STATUS_UNDFLIF_Msk) != 0U)
    {
        /* Set LLSI to SW mode */
        LLSI_SET_SW_MODE(target_LLSI);

        /* Disable LLSI */
        LLSI_DISABLE(target_LLSI);
        while((target_LLSI->CTL & LLSI_CTL_LLSIEN_Msk) != 0U)
        {
            /* Wait for LLSI disable */
        }

        /* Clear underflow flag */
        target_LLSI->STATUS = LLSI_STATUS_UNDFLIF_Msk;

        /* Reset PDMA */
        if(LED_GEN2_MAX_SUPPORT_PORT > target_port)
        {
            LED_Gen2_Port_Setting[target_port].LLSI_INT_Count = 0;
        }
        PDMA->CHRST = 1UL << target_port;
        while((PDMA->CHCTL & (1UL << target_port)) != 0U)
        {
            /* Wait for PDMA reset */
        }
        PDMA_SetREQSEL(target_port);
        PDMA->DSCT[target_port].CTL &= ~PDMA_DSCT_CTL_OPMODE_Msk;

        /* Set PDMA setting */
        if(LED_GEN2_MAX_SUPPORT_PORT > target_port)
        {
            if(LED_Gen2_Port_Setting[target_port].Use_Gen2 == (uint8_t)TRUE)
            {
                uint32_t i;
                const uint32_t GEN2_DESC_COUNT = (uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_GEN2_PDMA_DESC_NUM;

                PDMA_SetREQSEL(target_port);

                /* Point to first PDMA descriptor */
                PDMA->DSCT[target_port].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][0] - (PDMA->SCATBA);

                /* Even descriptor table configuration */
                for(i = 0U; i < GEN2_DESC_COUNT; i += 2U)
                {
                    /* Configure next descriptor table address */
                    LED_Gen2_PDMA_DESC[target_port][i].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][i + 1U] - (PDMA->SCATBA); /* next descriptor table is table i+1 */
                }

                /* Odd descriptor table configuration */
                for(i = 1U; i < (GEN2_DESC_COUNT - 1U); i += 2U)
                {
                    /* Configure next descriptor table address */
                    LED_Gen2_PDMA_DESC[target_port][i].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[target_port][i + 1U] - (PDMA->SCATBA); /* next descriptor table is table i+1 */
                }

                /* Last descriptor table configuration */
                /* Configure next descriptor table address */
                LED_Gen2_PDMA_DESC[target_port][GEN2_DESC_COUNT - 1U].NEXT = 0U; /* No next operation table. No effect in basic mode */
            }
            else
            {
                /* Transfer type is single transfer */
                PDMA_SetBurstType(target_port, PDMA_REQ_SINGLE, 0);

                /* Set source address, destination address */
                PDMA_SetTransferAddr(target_port, (uint32_t)PDMA_Mapping[target_port]->LED_Data, PDMA_SAR_INC, (uint32_t) & (target_LLSI->DATA), PDMA_DAR_FIX);
            }
        }
        /* Eanble PDMA */
        PDMA->CHCTL |= (1UL << target_port);

        /* Write dummy data */
        target_LLSI->CTL |= LLSI_CTL_LLSIEN_Msk;
        target_LLSI->STATUS |= LLSI_STATUS_LDT_Msk;
        target_LLSI->PCNT = 1U;
        target_LLSI->DATA = 0x00U;
    }
}

/**
  * @brief  Poll and handle PDMA abort events.
  * @return None
  * @details This function checks if any PDMA channel has aborted and performs
  *          recovery by resetting the affected LLSI and PDMA channels.
  */
void Polling_PDMA_Abort(void)
{
    /* Check abort flag */
    if((PDMA->INTSTS & PDMA_INTSTS_ABTIF_Msk) != 0U)
    {
        uint8_t target_port;

        /* Check which PDMA channel aborts */
        for(target_port = 0U; target_port < TOTAL_LED_AREA; target_port++)
        {
            if((PDMA->ABTSTS & (1UL << target_port)) != 0U)
            {
                uint8_t abort_port;
                for(abort_port = target_port; abort_port < LED_GEN2_MAX_STRIP_COUNT; abort_port++)
                {
                    /* Set target LLSI port */
                    LLSI_T * target_LLSI = (LLSI_T *)(LLSI0_BASE + (0x100000UL * ((uint32_t)abort_port & 0x1U)) + (0x200UL * ((uint32_t)abort_port >> 1U)));

                    /* Set LLSI to SW mode */
                    LLSI_SET_SW_MODE(target_LLSI);

                    /* Disable LLSI */
                    LLSI_DISABLE(target_LLSI);
                    while((target_LLSI->CTL & LLSI_CTL_LLSIEN_Msk) != 0U)
                    {
                        /* Wait for LLSI disable */
                    }

                    /* Reset PDMA */
                    if(LED_GEN2_MAX_SUPPORT_PORT > abort_port)
                    {
                        LED_Gen2_Port_Setting[abort_port].LLSI_INT_Count = 0;
                    }
                    PDMA->CHRST = 1UL << abort_port;
                    while((PDMA->CHCTL & (1UL << abort_port)) != 0U)
                    {
                        /* Wait for PDMA reset */
                    }
                    PDMA_SetREQSEL(abort_port);
                    PDMA->DSCT[abort_port].CTL &= ~PDMA_DSCT_CTL_OPMODE_Msk;

                    /* Clear abort flag */
                    PDMA->ABTSTS = (1UL << abort_port);

                    /* Set PDMA setting */
                    if(LED_GEN2_MAX_SUPPORT_PORT > abort_port)
                    {
                        if(LED_Gen2_Port_Setting[abort_port].Use_Gen2 == (uint8_t)TRUE)
                        {
                            uint8_t i;
                            const uint32_t GEN2_DESC_COUNT = (uint32_t)LED_GEN2_MAX_STRIP_COUNT * (uint32_t)LED_GEN2_PDMA_DESC_NUM;

                            PDMA_SetREQSEL(abort_port);

                            /* Point to first PDMA descriptor */
                            PDMA->DSCT[abort_port].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[abort_port][0] - (PDMA->SCATBA);

                            /* Even descriptor table configuration */
                            for(i = 0U; i < GEN2_DESC_COUNT; i += 2U)
                            {
                                /* Configure next descriptor table address */
                                LED_Gen2_PDMA_DESC[abort_port][i].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[abort_port][i + 1U] - (PDMA->SCATBA); /* next descriptor table is table i+1 */
                            }

                            /* Odd descriptor table configuration */
                            for(i = 1U; i < (GEN2_DESC_COUNT - 1U); i += 2U)
                            {
                                /* Configure next descriptor table address */
                                LED_Gen2_PDMA_DESC[abort_port][i].NEXT = (uint32_t)&LED_Gen2_PDMA_DESC[abort_port][i + 1U] - (PDMA->SCATBA); /* next descriptor table is table i+1 */
                            }

                            /* Last descriptor table configuration */
                            /* Configure next descriptor table address */
                            LED_Gen2_PDMA_DESC[abort_port][GEN2_DESC_COUNT - 1U].NEXT = 0U; /* No next operation table. No effect in basic mode */
                        }
                        else
                        {
                            /* Transfer type is single transfer */
                            PDMA_SetBurstType(abort_port, PDMA_REQ_SINGLE, 0);

                            /* Set source address, destination address */
                            PDMA_SetTransferAddr(abort_port, (uint32_t)PDMA_Mapping[abort_port]->LED_Data, PDMA_SAR_INC, (uint32_t) & (target_LLSI->DATA), PDMA_DAR_FIX);
                        }
                    }
                    /* Eanble PDMA */
                    PDMA->CHCTL |= (1UL << abort_port);

                    /* Write dummy data */
                    LLSI_ENABLE(target_LLSI);
                    LLSI_SET_LAST_DATA(target_LLSI);
                    target_LLSI->PCNT = 1U;
                    target_LLSI->DATA = 0x00U;
                }
            }
        }
    }
}

/*------IRQ Handlers------------------------------------------*/
/**
  * @brief  LLSI0 IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the LLSI0 interrupt handler. It handles the PDMA done flag,
  *          LLSI interrupt count, and switches to software mode when the transfer is complete.
  *          It also clears the reset command and frame end interrupt flags, and checks for
  *          LLSI underflow condition.
  */
void LLSI0_IRQHandler(void)
{
    if(!PDMA_Mapping[0]->fPDMA_Done)
    {
        if(LED_Gen2_Port_Setting[0].LLSI_INT_Count > 0U)
        {
            LED_Gen2_Port_Setting[0].LLSI_INT_Count--;
            if(LED_Gen2_Port_Setting[0].LLSI_INT_Count == 0U)
            {
                PDMA_Mapping[0]->fPDMA_Done = 1;
                LLSI_SET_SW_MODE(LLSI0);
            }
        }
        else
        {
            PDMA_Mapping[0]->fPDMA_Done = 1;
            LLSI_SET_SW_MODE(LLSI0);
        }
    }

    /* Clear interrupt flag */
    LLSI_ClearIntFlag(LLSI0, LLSI_RSTC_INT_MASK | LLSI_FEND_INT_MASK);

    /* Check if LLSI underflow */
    LLSI_Underflow_Handler(0);
}

/**
  * @brief  LLSI1 IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the LLSI1 interrupt handler. It handles the PDMA done flag,
  *          LLSI interrupt count, and switches to software mode when the transfer is complete.
  *          It also clears the reset command and frame end interrupt flags, and checks for
  *          LLSI underflow condition.
  */
void LLSI1_IRQHandler(void)
{
    if(!PDMA_Mapping[1]->fPDMA_Done)
    {
        if(LED_Gen2_Port_Setting[1].LLSI_INT_Count > 0U)
        {
            LED_Gen2_Port_Setting[1].LLSI_INT_Count--;
            if(LED_Gen2_Port_Setting[1].LLSI_INT_Count == 0U)
            {
                PDMA_Mapping[1]->fPDMA_Done = 1;
                LLSI_SET_SW_MODE(LLSI1);
            }
        }
        else
        {
            PDMA_Mapping[1]->fPDMA_Done = 1;
            LLSI_SET_SW_MODE(LLSI1);
        }
    }

    /* Clear interrupt flag */
    LLSI_ClearIntFlag(LLSI1, LLSI_RSTC_INT_MASK | LLSI_FEND_INT_MASK);

    /* Check if LLSI underflow */
    LLSI_Underflow_Handler(1);
}

/**
  * @brief  LLSI2 IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the LLSI2 interrupt handler. It handles the PDMA done flag,
  *          LLSI interrupt count, and switches to software mode when the transfer is complete.
  *          It also clears the reset command and frame end interrupt flags, and checks for
  *          LLSI underflow condition.
  */
void LLSI2_IRQHandler(void)
{
    if(!PDMA_Mapping[2]->fPDMA_Done)
    {
        if(LED_Gen2_Port_Setting[2].LLSI_INT_Count > 0U)
        {
            LED_Gen2_Port_Setting[2].LLSI_INT_Count--;
            if(LED_Gen2_Port_Setting[2].LLSI_INT_Count == 0U)
            {
                PDMA_Mapping[2]->fPDMA_Done = 1;
                LLSI_SET_SW_MODE(LLSI2);
            }
        }
        else
        {
            PDMA_Mapping[2]->fPDMA_Done = 1;
            LLSI_SET_SW_MODE(LLSI2);
        }
    }

    /* Clear interrupt flag */
    LLSI_ClearIntFlag(LLSI2, LLSI_RSTC_INT_MASK | LLSI_FEND_INT_MASK);

    /* Check if LLSI underflow */
    LLSI_Underflow_Handler(2);
}

/**
  * @brief  LLSI3 IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the LLSI3 interrupt handler. It handles the PDMA done flag,
  *          LLSI interrupt count, and switches to software mode when the transfer is complete.
  *          It also clears the reset command and frame end interrupt flags, and checks for
  *          LLSI underflow condition.
  */
void LLSI3_IRQHandler(void)
{
    if(!PDMA_Mapping[3]->fPDMA_Done)
    {
        if(LED_Gen2_Port_Setting[3].LLSI_INT_Count > 0U)
        {
            LED_Gen2_Port_Setting[3].LLSI_INT_Count--;
            if(LED_Gen2_Port_Setting[3].LLSI_INT_Count == 0U)
            {
                PDMA_Mapping[3]->fPDMA_Done = 1;
                LLSI_SET_SW_MODE(LLSI3);
            }
        }
        else
        {
            PDMA_Mapping[3]->fPDMA_Done = 1;
            LLSI_SET_SW_MODE(LLSI3);
        }
    }

    /* Clear interrupt flag */
    LLSI_ClearIntFlag(LLSI3, LLSI_RSTC_INT_MASK | LLSI_FEND_INT_MASK);

    /* Check if LLSI underflow */
    LLSI_Underflow_Handler(3);
}

/**
  * @brief  LLSI4 IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the LLSI4 interrupt handler. It handles the PDMA done flag,
  *          LLSI interrupt count, and switches to software mode when the transfer is complete.
  *          It also clears the reset command and frame end interrupt flags, and checks for
  *          LLSI underflow condition.
  */
void LLSI4_IRQHandler(void)
{
    if(!PDMA_Mapping[4]->fPDMA_Done)
    {
        if(LED_Gen2_Port_Setting[4].LLSI_INT_Count > 0U)
        {
            LED_Gen2_Port_Setting[4].LLSI_INT_Count--;
            if(LED_Gen2_Port_Setting[4].LLSI_INT_Count == 0U)
            {
                PDMA_Mapping[4]->fPDMA_Done = 1;
                LLSI_SET_SW_MODE(LLSI4);
            }
        }
        else
        {
            PDMA_Mapping[4]->fPDMA_Done = 1;
            LLSI_SET_SW_MODE(LLSI4);
        }
    }

    /* Clear interrupt flag */
    LLSI_ClearIntFlag(LLSI4, LLSI_RSTC_INT_MASK | LLSI_FEND_INT_MASK);

    /* Check if LLSI underflow */
    LLSI_Underflow_Handler(4);
}

/**
  * @brief  LLSI5 IRQ Handler.
  * @param  None
  * @return None
  * @details This function is the LLSI5 interrupt handler. It handles the PDMA done flag,
  *          LLSI interrupt count, and switches to software mode when the transfer is complete.
  *          It also clears the reset command and frame end interrupt flags, and checks for
  *          LLSI underflow condition.
  */
void LLSI5_IRQHandler(void)
{
    if(!PDMA_Mapping[5]->fPDMA_Done)
    {
        if(LED_Gen2_Port_Setting[5].LLSI_INT_Count > 0U)
        {
            LED_Gen2_Port_Setting[5].LLSI_INT_Count--;
            if(LED_Gen2_Port_Setting[5].LLSI_INT_Count == 0U)
            {
                PDMA_Mapping[5]->fPDMA_Done = 1;
                LLSI_SET_SW_MODE(LLSI5);
            }
        }
        else
        {
            PDMA_Mapping[5]->fPDMA_Done = 1;
            LLSI_SET_SW_MODE(LLSI5);
        }
    }

    /* Clear interrupt flag */
    LLSI_ClearIntFlag(LLSI5, LLSI_RSTC_INT_MASK | LLSI_FEND_INT_MASK);

    /* Check if LLSI underflow */
    LLSI_Underflow_Handler(5);
}

/**
  * @brief  Set a single color for all LEDs in the specified range.
  * @param[out] LED_DATA Pointer to the LED data buffer.
  * @param[in]  TotalLED Total number of LEDs to set.
  * @param[in]  Offset Byte offset in the LED data buffer.
  * @param[in]  Data_R Red color value.
  * @param[in]  Data_G Green color value.
  * @param[in]  Data_B Blue color value.
  * @return None
  * @details This function fills the LED data buffer with the specified RGB color.
  */
void Set_Single(uint8_t *LED_DATA, uint32_t TotalLED, uint32_t Offset, uint8_t Data_R, uint8_t Data_G, uint8_t Data_B)
{
    uint32_t i;

    for(i = 0U; i < TotalLED; i++)
    {
        LED_DATA[Offset + (i * 3U) + 0U] = Data_R;
        LED_DATA[Offset + (i * 3U) + 1U] = Data_G;
        LED_DATA[Offset + (i * 3U) + 2U] = Data_B;
    }
}

/**
  * @brief  Set LED data from a display array with brightness scaling.
  * @param[out] LED_DATA Pointer to the LED data buffer.
  * @param[in]  TotalLED Total number of LEDs to set.
  * @param[in]  Offset Byte offset in the LED data buffer.
  * @param[in]  DisplayData Pointer to the source display data array.
  * @param[in]  MaxBright Maximum brightness value for scaling.
  * @return None
  * @details This function copies display data to the LED buffer with brightness adjustment.
  */
void Set_Array(uint8_t *LED_DATA, uint32_t TotalLED, uint32_t Offset, const uint8_t *DisplayData, uint8_t MaxBright)
{
    uint32_t i;

    for(i = 0U; i < TotalLED; i++)
    {
        uint8_t TempR;
        uint8_t TempG;
        uint8_t TempB;

        TempR = HDIV_Div((int32_t)DisplayData[(i * 3U) + 0U] * (int32_t)MaxBright, (int16_t)0xFF);
        TempG = HDIV_Div((int32_t)DisplayData[(i * 3U) + 1U] * (int32_t)MaxBright, (int16_t)0xFF);
        TempB = HDIV_Div((int32_t)DisplayData[(i * 3U) + 2U] * (int32_t)MaxBright, (int16_t)0xFF);
        LED_DATA[Offset + (i * 3U) + 0U] = TempR;
        LED_DATA[Offset + (i * 3U) + 1U] = TempG;
        LED_DATA[Offset + (i * 3U) + 2U] = TempB;
    }
}

/**
  * @brief  Set LED data from a display array in reverse order with brightness scaling.
  * @param[out] LED_DATA Pointer to the LED data buffer.
  * @param[in]  TotalLED Total number of LEDs to set.
  * @param[in]  Offset Byte offset in the LED data buffer.
  * @param[in]  DisplayData Pointer to the source display data array.
  * @param[in]  MaxBright Maximum brightness value for scaling.
  * @return None
  * @details This function copies display data to the LED buffer in reverse order with brightness adjustment.
  */
void Set_InverseArray(uint8_t *LED_DATA, uint32_t TotalLED, uint32_t Offset, const uint8_t *DisplayData, uint8_t MaxBright)
{
    uint32_t i;
    uint32_t j;

    j = TotalLED - 1U;
    for(i = 0U; i < TotalLED; i++)
    {
        uint8_t TempR;
        uint8_t TempG;
        uint8_t TempB;

        TempR = HDIV_Div((int32_t)DisplayData[(j * 3U) + 0U] * (int32_t)MaxBright, (int16_t)0xFF);
        TempG = HDIV_Div((int32_t)DisplayData[(j * 3U) + 1U] * (int32_t)MaxBright, (int16_t)0xFF);
        TempB = HDIV_Div((int32_t)DisplayData[(j * 3U) + 2U] * (int32_t)MaxBright, (int16_t)0xFF);
        LED_DATA[Offset + (i * 3U) + 0U] = TempR;
        LED_DATA[Offset + (i * 3U) + 1U] = TempG;
        LED_DATA[Offset + (i * 3U) + 2U] = TempB;
        j--;
    }
}

/**
  * @brief  Configure PDMA transfer for LED data output.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function sets the PDMA transfer count and mode for LED data transmission.
  */
void Set_LED_Data(volatile struct LED_Setting_Tag* LED_Setting)
{
    uint32_t u32Count;

    /* Calculate transfer count */
    u32Count = (LED_Setting->LEDNum * 3U) / 4U;
    if(((LED_Setting->LEDNum * 3U) % 4U) != 0U)
    {
        u32Count++;
    }

    /* Set transfer count */
    PDMA_SetTransferCnt(LED_Setting->LLSI_Num, PDMA_WIDTH_32, u32Count);

    /* Set request source */
    PDMA_SetTransferMode(LED_Setting->LLSI_Num, PDMA_LLSI0 + LED_Setting->LLSI_Num, FALSE, 0);    // PDMA_LLSI0 = 36

    /* Clear done flag */
    LED_Setting->fPDMA_Done = 0;
}

/**
  * @brief  Clear all LED data and trigger PDMA transfer.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function clears the LED data buffer and initiates a transfer.
  */
void Clear_LED_Data(volatile struct LED_Setting_Tag* LED_Setting)
{
    uint32_t i;

    for(i = 0U; i < LED_Setting->Array_Size; i++)
    {
        LED_Setting->LED_Data[i] = 0x0U;
    }

    /* Set data */
    Set_LED_Data(LED_Setting);
}

/*------Lighting Mode-----------------------------------------*/
/**
  * @brief  LED off mode - turn off all LEDs.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function sets all LED colors to zero (off).
  */
void FUNC_Off(volatile struct LED_Setting_Tag* LED_Setting)
{
    /* Mapping Color to LED Format */
    Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, 0, 0, 0);
}

/**
  * @brief  LED static mode - display a single solid color.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function displays a static color on all LEDs with brightness adjustment.
  */
void FUNC_Static(volatile struct LED_Setting_Tag* LED_Setting)
{
    uint32_t TempR;
    uint32_t TempG;
    uint32_t TempB;

    /* Calculate Color */
    TempR = HDIV_Div(((int32_t)LED_Setting->Color_R * (int32_t)LED_Setting->Brightness), (int16_t)0xFF);
    TempG = HDIV_Div(((int32_t)LED_Setting->Color_G * (int32_t)LED_Setting->Brightness), (int16_t)0xFF);
    TempB = HDIV_Div(((int32_t)LED_Setting->Color_B * (int32_t)LED_Setting->Brightness), (int16_t)0xFF);

    /* Mapping Color to LED Format */
    Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t)TempR, (uint8_t)TempG, (uint8_t)TempB);
}

/**
  * @brief  LED breathing mode - pulsing brightness effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates a breathing effect by gradually changing brightness.
  */
void FUNC_Breathing(volatile struct LED_Setting_Tag* LED_Setting)
{
    static const uint8_t BreathingBright[BreathingArraySize]   = {  0,   0,   0,   0,   1,   1,   2,   3,   4,   5,
                                                                    7,   8,  10,  11,  13,  15,  17,  19,  21,  23,
                                                                    25,  28,  30,  32,  35,  37,  40,  42,  45,  47,
                                                                    50,  52,  55,  57,  60,  62,  65,  67,  70,  72,
                                                                    75,  77,  79,  81,  83,  85,  87,  89,  90,  92,
                                                                    93,  95,  96,  97,  98,  99,  99, 100, 100, 100,
                                                                    100, 100, 100, 100, 100,  99,  99,  98,  97,  96,
                                                                    95,  93,  92,  90,  89,  87,  85,  83,  81,  79,
                                                                    77,  75,  72,  70,  67,  65,  62,  60,  57,  55,
                                                                    52,  50,  47,  45,  42,  40,  37,  34,  32,  30,
                                                                    28,  25,  23,  21,  19,  17,  15,  13,  11,  10,
                                                                    8,   7,   5,   4,   3,   2,   1,   1,   0,   0,
                                                                    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
                                                                    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
                                                                    0,   0,   0,   0,   0,   0,   0,   0,   0,   0
                                                                 };
    uint32_t Temp;
    uint32_t TempR;
    uint32_t TempG;
    uint32_t TempB;
    uint32_t TimeInPhase;
    uint32_t PhasePeriod;
    const int16_t BrightnessDivisor = (int16_t)25500;

    TimeInPhase = 8U + (uint32_t)HDIV_Div((int32_t)LED_Setting->Speed, 10);
    PhasePeriod = TimeInPhase * BreathingArraySize;

    /* Calculate Color */
    Temp = (uint32_t)HDIV_Mod(HDIV_Div((int32_t)LED_Setting->TimeCounter, (int16_t)TimeInPhase), (int16_t)BreathingArraySize);

    int32_t BrightnessDividend;

    BrightnessDividend = ((int32_t)LED_Setting->Color_R * (int32_t)LED_Setting->Brightness) * (int32_t)BreathingBright[Temp];
    TempR = (uint32_t)HDIV_Div(BrightnessDividend, BrightnessDivisor);

    BrightnessDividend = ((int32_t)LED_Setting->Color_G * (int32_t)LED_Setting->Brightness) * (int32_t)BreathingBright[Temp];
    TempG = (uint32_t)HDIV_Div(BrightnessDividend, BrightnessDivisor);

    BrightnessDividend = ((int32_t)LED_Setting->Color_B * (int32_t)LED_Setting->Brightness) * (int32_t)BreathingBright[Temp];
    TempB = (uint32_t)HDIV_Div(BrightnessDividend, BrightnessDivisor);

    /* Mapping Color to LED Format */
    Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t)TempR, (uint8_t)TempG, (uint8_t)TempB);

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= PhasePeriod)
    {
        LED_Setting->TimeCounter -= PhasePeriod;
    }
}

/**
  * @brief  LED strobe mode - flashing on/off effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates a strobe effect by alternating between on and off states.
  */
void FUNC_Strobe(volatile struct LED_Setting_Tag* LED_Setting)
{
    const uint32_t StrobePhase = (5U * LED_Setting->Speed) + 275U;

    /* Reset CountingTime */
    while(LED_Setting->TimeCounter >= (StrobePhase * 2U))
    {
        LED_Setting->TimeCounter -= (StrobePhase * 2U);
    }

    /* Extinguish */
    if(LED_Setting->TimeCounter < StrobePhase)
    {
        /* Mapping Color to LED Format */
        Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, 0, 0, 0);
    }
    /* Lighten */
    else
    {
        uint32_t TempR;
        uint32_t TempG;
        uint32_t TempB;

        /* Calculate Color */
        TempR = HDIV_Div(((int32_t)LED_Setting->Color_R * (int32_t)LED_Setting->Brightness), (int16_t)0xFF);
        TempG = HDIV_Div(((int32_t)LED_Setting->Color_G * (int32_t)LED_Setting->Brightness), (int16_t)0xFF);
        TempB = HDIV_Div(((int32_t)LED_Setting->Color_B * (int32_t)LED_Setting->Brightness), (int16_t)0xFF);

        /* Mapping Color to LED Format */
        Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t)TempR, (uint8_t)TempG, (uint8_t)TempB);
    }
}

/**
  * @brief  LED cycling mode - cycle through colors.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function cycles through RGB colors at a configurable speed.
  */
void FUNC_Cycling(volatile struct LED_Setting_Tag* LED_Setting)
{
    uint32_t PhasePeriod;

    PhasePeriod = 500U + ((uint32_t)LED_Setting->Speed * 10U);

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= PhasePeriod)
    {
        LED_Setting->TimeCounter -= PhasePeriod;

        /* Switch to next color state. */
        if(LED_Setting->ColorIndex == (uint8_t)eColorRed)
        {
            LED_Setting->ColorIndex = (uint8_t)eColorGreen;
        }
        else if(LED_Setting->ColorIndex == (uint8_t)eColorGreen)
        {
            LED_Setting->ColorIndex = (uint8_t)eColorBlue;
        }
        else if(LED_Setting->ColorIndex == (uint8_t)eColorBlue)
        {
            LED_Setting->ColorIndex = (uint8_t)eColorRed;
        }
        else
        {
            /* No action for other color states */
        }
    }

    /* Mapping Color to LED Format */
    Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, \
               HDIV_Div(((int32_t)RainbowColor[LED_Setting->ColorIndex][0] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF), \
               HDIV_Div(((int32_t)RainbowColor[LED_Setting->ColorIndex][1] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF), \
               HDIV_Div(((int32_t)RainbowColor[LED_Setting->ColorIndex][2] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF));
}

/**
  * @brief  LED random mode - display random colors.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function displays random colors from the rainbow color table.
  */
void FUNC_Random(volatile struct LED_Setting_Tag* LED_Setting)
{
    static uint8_t u8RandColorIndex = eColorRed;
    uint32_t PhasePeriod;

    PhasePeriod = 500U + ((uint32_t)LED_Setting->Speed * 10U);

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= PhasePeriod)
    {
        uint8_t temp;

        LED_Setting->TimeCounter -= PhasePeriod;

        /* Calculate next random color state. */
        /* If next state is same as current state, random again. */
        do
        {
            int32_t RanMod = HDIV_Mod(rand(), (int16_t)1024);

            temp = (uint8_t)((RainbowSize * (uint32_t)RanMod) / 1024U);
        }
        while(temp == u8RandColorIndex);

        /* Set next color state index. */
        u8RandColorIndex = temp;
    }

    /* Mapping Color to LED Format */
    Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, \
               HDIV_Div(((int32_t)RainbowColor[u8RandColorIndex][0] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF), \
               HDIV_Div(((int32_t)RainbowColor[u8RandColorIndex][1] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF), \
               HDIV_Div(((int32_t)RainbowColor[u8RandColorIndex][2] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF));
}

/**
  * @brief  LED music mode - audio-reactive lighting effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates lighting effects that respond to audio volume levels.
  *          Supports POP, JAZZ, and Mixed modes.
  */
void FUNC_Music(volatile struct LED_Setting_Tag* LED_Setting)
{
    static uint32_t i;
    static uint32_t j;
    uint8_t POP_Color[3] = {0};
    uint8_t ColorRGB[3];
    uint32_t Unit_Volume = HDIV_Div(((int32_t)LED_Setting->Main_Volume * (int32_t)LED_Setting->LEDNum), (int16_t)100);
    uint8_t JAZZ_Display[LED_GEN2_MAX_LED_NUMBER][3];

    /* Cache color values to avoid pointer arithmetic on struct members */
    ColorRGB[0] = LED_Setting->Color_R;
    ColorRGB[1] = LED_Setting->Color_G;
    ColorRGB[2] = LED_Setting->Color_B;

    /* Init Array */
    for(j = 0U; j < LED_Setting->LEDNum; j++)
    {
        for(i = 0U; i < 3U; i++)
        {
            JAZZ_Display[j][i] = 0U;
        }
    }

    /* POP */
    if(LED_Setting->Music_Action == (uint8_t)Music_POP)
    {
        for(i = 0U; i < 3U; i++)
        {
            uint32_t POP_MixBlue;
            uint32_t POP_MixRed;

            POP_MixBlue = (uint32_t)HDIV_Div(((int32_t)RainbowColor[eColorBlue][i] * ((int32_t)100 - (int32_t)LED_Setting->Main_Volume)), (int16_t)100);
            POP_MixRed = (uint32_t)HDIV_Div(((int32_t)RainbowColor[eColorRed][i] * (int32_t)LED_Setting->Main_Volume), (int16_t)100);
            POP_Color[i] = (uint8_t)(POP_MixBlue + POP_MixRed);
        }

        /* Mapping Color to LED Format */
        Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, \
                   HDIV_Div(((int32_t)POP_Color[0] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF), \
                   HDIV_Div(((int32_t)POP_Color[1] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF), \
                   HDIV_Div(((int32_t)POP_Color[2] * (int32_t)LED_Setting->Brightness), (int16_t)0xFF));
    }
    /* JAZZ */
    else if(LED_Setting->Music_Action == (uint8_t)Music_JAZZ)
    {
        for(j = 0U; j < Unit_Volume; j++)
        {
            for(i = 0U; i < 3U; i++)
            {
                JAZZ_Display[j][i] = ColorRGB[i];
            }
        }

        /* Mapping Color to LED Format */
        /* Direction forward or backward */
        if(LED_Setting->Direction == (uint8_t)Dir_Forward)
        {
            Set_Array(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)JAZZ_Display, LED_Setting->Brightness);
        }
        else if(LED_Setting->Direction == (uint8_t)Dir_Backward)
        {
            Set_InverseArray(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)JAZZ_Display, LED_Setting->Brightness);
        }
        else
        {
            /* No action for other directions */
        }
    }
    /* Mixed */
    else if(LED_Setting->Music_Action == (uint8_t)Music_Mixed)
    {
        for(i = 0U; i < 3U; i++)
        {
            uint32_t POP_MixBlue;
            uint32_t POP_MixRed;

            POP_MixBlue = (uint32_t)HDIV_Div(((int32_t)RainbowColor[eColorBlue][i] * ((int32_t)100 - (int32_t)LED_Setting->Main_Volume)), (int16_t)100);
            POP_MixRed = (uint32_t)HDIV_Div(((int32_t)RainbowColor[eColorRed][i] * (int32_t)LED_Setting->Main_Volume), (int16_t)100);
            POP_Color[i] = (uint8_t)(POP_MixBlue + POP_MixRed);
        }

        for(j = 0U; j < Unit_Volume; j++)
        {
            for(i = 0U; i < 3U; i++)
            {
                JAZZ_Display[j][i] = POP_Color[i];
            }
        }

        /* Mapping Color to LED Format */
        /* Direction forward or backward */
        if(LED_Setting->Direction == (uint8_t)Dir_Forward)
        {
            Set_Array(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)JAZZ_Display, LED_Setting->Brightness);
        }
        else if(LED_Setting->Direction == (uint8_t)Dir_Backward)
        {
            Set_InverseArray(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)JAZZ_Display, LED_Setting->Brightness);
        }
        else
        {
            /* No action for other directions */
        }
    }
    else
    {
        /* No action for other music actions */
    }
}

/**
  * @brief  LED wave mode - color wave transition effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates a smooth wave transition between rainbow colors.
  */
void FUNC_Wave(volatile struct LED_Setting_Tag* LED_Setting)
{
    static uint32_t i;
    uint32_t DeltaT = 800U + (LED_Setting->Speed * 4U);
    uint32_t CurrentTime;
    uint8_t Color1[3];
    uint8_t Color2[3];
    uint8_t DisplayColor[3];
    uint32_t Temp;

    if(LED_Setting->Direction == (uint8_t)Dir_Forward)
    {
        /* Take Color1 and Color2 from Rainbow array by TimeCounter */
        Temp = HDIV_Mod(HDIV_Div((int32_t)LED_Setting->TimeCounter, (int16_t)DeltaT), (int16_t)RainbowSize);
        for(i = 0U; i < 3U; i++)
        {
            /* Set Color1 */
            Color1[i] = RainbowColor[Temp][i];
            /* Set Color2 */
            {
                uint32_t Color2Index;

                Color2Index = HDIV_Mod((int32_t)Temp + (int32_t)1U, (int16_t)RainbowSize);
                Color2[i] = RainbowColor[Color2Index][i];
            }
        }
    }
    else if(LED_Setting->Direction == (uint8_t)Dir_Backward)
    {
        /* Take Color1 and Color2 from Rainbow array by TimeCounter */
        Temp = HDIV_Mod(HDIV_Div((int32_t)LED_Setting->TimeCounter, (int16_t)DeltaT), (int16_t)RainbowSize);
        for(i = 0U; i < 3U; i++)
        {
            /* Set Color1 */
            Color1[i] = RainbowColor[RainbowSize - 1U - Temp][i];
            /* Set Color2 */
            {
                uint32_t Color2Index;

                Color2Index = HDIV_Mod(((((int32_t)RainbowSize + (int32_t)RainbowSize) - (int32_t)2) - (int32_t)Temp), (int16_t)RainbowSize);
                Color2[i] = RainbowColor[Color2Index][i];
            }
        }
    }
    else
    {
        /* No action for other directions */
    }

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= (DeltaT * RainbowSize))
    {
        LED_Setting->TimeCounter -= (DeltaT * RainbowSize);
    }

    /* Judge current time and set mixed Displaycolor by color1 and color2 */
    CurrentTime = HDIV_Mod((int32_t)LED_Setting->TimeCounter, (int16_t)DeltaT);
    for(i = 0U; i < 3U; i++)
    {
        uint32_t MIX_Color1;
        uint32_t MIX_Color2;

        MIX_Color1 = (uint32_t)HDIV_Div(((int32_t)Color1[i] * ((int32_t)DeltaT - (int32_t)CurrentTime)), (int16_t)DeltaT);
        MIX_Color2 = (uint32_t)HDIV_Div(((int32_t)Color2[i] * (int32_t)CurrentTime), (int16_t)DeltaT);
        DisplayColor[i] = (uint8_t)(MIX_Color1 + MIX_Color2);
    }

    /* Mapping Color to LED Format */
    Set_Single(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, DisplayColor[0], DisplayColor[1], DisplayColor[2]);
}

/**
  * @brief  LED spring mode - meteor-like bouncing effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates a spring/meteor effect that moves forward and backward.
  */
void FUNC_Spring(volatile struct LED_Setting_Tag* LED_Setting)
{
    uint8_t DisplayColor[LED_GEN2_MAX_LED_NUMBER][3];
    uint8_t Color[cMeteor_LED][3];
    uint8_t ColorRGB[3];
    uint32_t Duration;
    uint32_t Loop;
    uint32_t DeltaT;
    uint32_t DelayT;
    uint32_t TempColor;
    uint32_t Spring_i;
    uint32_t Spring_j;

    /* Cache color values to avoid pointer arithmetic on struct members */
    ColorRGB[0] = LED_Setting->Color_R;
    ColorRGB[1] = LED_Setting->Color_G;
    ColorRGB[2] = LED_Setting->Color_B;

    /* Init Array */
    for(Spring_j = 0U; Spring_j < (LED_Setting->LEDNum + (2U * cMeteor_LED)); Spring_j++)
    {
        for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
        {
            DisplayColor[Spring_j][Spring_i] = 0U;
        }
    }

    /* DeltaT is unit time */
    DeltaT = 5U + (uint32_t)HDIV_Div((int32_t)LED_Setting->Speed, 20);

    /* Duration is one time pass through */
    Duration = DeltaT * (LED_Setting->LEDNum + (cMeteor_LED * 2U));

    /* DelayT is delay on two ends */
    DelayT = HDIV_Div((int32_t)LED_Setting->LEDNum * (int32_t)DeltaT, 2U);

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= (2U * (Duration + DelayT)))
    {
        LED_Setting->TimeCounter -= (2U * (Duration + DelayT));
    }

    /* Forward */
    if(LED_Setting->TimeCounter < Duration)
    {
        /* Loop to indicate which LED for first Color */
        Loop = HDIV_Div((int32_t)LED_Setting->TimeCounter, (int16_t)DeltaT);

        for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
        {
            TempColor = (uint32_t)ColorRGB[Spring_i];

            /* 1st 100%*/
            Color[0][Spring_i] = (uint8_t)TempColor;
            /* 2nd 75% */
            Color[1][Spring_i] = (uint8_t)((TempColor * 3U) >> 2);
            /* 3rd 50% */
            Color[2][Spring_i] = (uint8_t)(TempColor >> 1);
            /* 4th 25% */
            Color[3][Spring_i] = (uint8_t)(TempColor >> 2);
        }

        for(Spring_j = Loop; Spring_j < (Loop + cMeteor_LED); Spring_j++)
        {
            for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
            {
                DisplayColor[Spring_j][Spring_i] = Color[Spring_j - Loop][Spring_i];
            }
        }
    }
    /* All Extinguish */
    else if(LED_Setting->TimeCounter < (Duration + DelayT))
    {
        for(Spring_j = 0U; Spring_j < ((uint32_t)LED_Setting->LEDNum + (2U * cMeteor_LED)); Spring_j++)
        {
            for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
            {
                DisplayColor[Spring_j][Spring_i] = 0U;
            }
        }
    }
    else if(LED_Setting->TimeCounter < ((2U * Duration) + DelayT))
    {
        /* Loop to indicate which LED for first Color */
        Loop = (uint32_t)HDIV_Div(((int32_t)LED_Setting->TimeCounter - ((int32_t)Duration + (int32_t)DelayT)), (int16_t)DeltaT);

        for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
        {
            TempColor = (uint32_t)ColorRGB[Spring_i];

            /* 1st 25%*/
            Color[0][Spring_i] = (uint8_t)(TempColor >> 2);
            /* 2nd 50% */
            Color[1][Spring_i] = (uint8_t)(TempColor >> 1);
            /* 3rd 75% */
            Color[2][Spring_i] = (uint8_t)((TempColor * 3U) >> 2);
            /* 4th 100% */
            Color[3][Spring_i] = (uint8_t)TempColor;
        }

        for(Spring_j = ((uint32_t)LED_Setting->LEDNum + cMeteor_LED - Loop); Spring_j < ((uint32_t)LED_Setting->LEDNum + cMeteor_LED - Loop + cMeteor_LED); Spring_j++)
        {
            for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
            {
                DisplayColor[Spring_j][Spring_i] = Color[Spring_j - ((uint32_t)LED_Setting->LEDNum + cMeteor_LED - Loop)][Spring_i];
            }
        }
    }
    /* All Extinguish */
    else
    {
        for(Spring_j = 0U; Spring_j < ((uint32_t)LED_Setting->LEDNum + (2U * cMeteor_LED)); Spring_j++)
        {
            for(Spring_i = 0U; Spring_i < 3U; Spring_i++)
            {
                DisplayColor[Spring_j][Spring_i] = 0U;
            }
        }
    }

    /* Mapping Color to LED Format */
    /* Direction forward or backward */
    if(LED_Setting->Direction == (uint8_t)Dir_Forward)
    {
        Set_Array(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, &DisplayColor[cMeteor_LED][0], LED_Setting->Brightness);
    }
    else if(LED_Setting->Direction == (uint8_t)Dir_Backward)
    {
        Set_InverseArray(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, &DisplayColor[cMeteor_LED][0], LED_Setting->Brightness);
    }
    else
    {
        /* No action for other directions */
    }
}

/**
  * @brief  LED water mode - flowing water lighting effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates a flowing water effect with color transitions.
  */
void FUNC_Water(volatile struct LED_Setting_Tag* LED_Setting)
{
    const uint8_t Brightness[4] = {100U, 15U, 5U, 15U};
    const uint8_t MeteorNum = 4U;
    static uint32_t i;
    static uint32_t j;
    uint32_t Cursor;
    uint8_t DisplayColor[LED_GEN2_MAX_LED_NUMBER][3];
    uint8_t Color[3];
    uint32_t MotionPeriod;
    uint32_t TimeInPhase;
    uint32_t PhasePeriod;

    PhasePeriod = 1000U + ((uint32_t)LED_Setting->Speed * 4U);
    MotionPeriod = HDIV_Div((int32_t)PhasePeriod, 8U);
    TimeInPhase = HDIV_Mod((int32_t)LED_Setting->TimeCounter, (int16_t)PhasePeriod);

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= PhasePeriod)
    {
        LED_Setting->TimeCounter -= PhasePeriod;

        /* If color index is overflow, reset color index. */
        if((uint32_t)LED_Setting->ColorIndex >= (RainbowSize - 1U))
        {
            LED_Setting->ColorIndex = (uint8_t)eColorRed;
        }
        else
        {
            LED_Setting->ColorIndex++;
        }
    }

    /* Set Mixed Color = Color1 + Color2 */
    for(i = 0U; i < 3U; i++)
    {
        uint32_t ColorIndex2;
        uint32_t MIX_Color1;
        uint32_t MIX_Color2;

        ColorIndex2 = HDIV_Mod(((int32_t)LED_Setting->ColorIndex + (int32_t)1), (int16_t)RainbowSize);
        MIX_Color1 = (uint32_t)HDIV_Div(((int32_t)RainbowColor[LED_Setting->ColorIndex][i] * ((int32_t)PhasePeriod - (int32_t)TimeInPhase)), (int16_t)PhasePeriod);
        MIX_Color2 = (uint32_t)HDIV_Div(((int32_t)RainbowColor[ColorIndex2][i] * (int32_t)TimeInPhase), (int16_t)PhasePeriod);
        Color[i] = (uint8_t)(MIX_Color1 + MIX_Color2);
    }

    /* Calculate the cursor for moving the Brightness */
    Cursor = HDIV_Mod(HDIV_Div((int32_t)LED_Setting->TimeCounter, (int16_t)MotionPeriod), (int16_t)MeteorNum);

    /* Sets the Light Bar array and modified the brightness for meteor effect. */
    for(j = 0U; j < LED_Setting->LEDNum; j++)
    {
        for(i = 0U; i < 3U; i++)
        {
            uint32_t BrightnessIndex;
            uint32_t tmpCursorJ;

            tmpCursorJ = Cursor + j;
            BrightnessIndex = HDIV_Mod((int32_t)tmpCursorJ, (int16_t)MeteorNum);
            DisplayColor[j][i] = (uint8_t)HDIV_Div(((int32_t)Color[i] * (int32_t)Brightness[BrightnessIndex]), (int16_t)100);
        }
    }

    /* Mapping Color to LED Format */
    /* Direction forward or backward */
    if(LED_Setting->Direction == (uint8_t)Dir_Forward)
    {
        Set_InverseArray(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)DisplayColor, LED_Setting->Brightness);
    }
    else if(LED_Setting->Direction == (uint8_t)Dir_Backward)
    {
        Set_Array(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)DisplayColor, LED_Setting->Brightness);
    }
    else
    {
        /* No action for other directions */
    }
}

/**
  * @brief  LED rainbow mode - rainbow color gradient effect.
  * @param[in]  LED_Setting Pointer to the LED setting structure.
  * @return None
  * @details This function creates a rainbow gradient across all LEDs with smooth color transitions.
  */
void FUNC_Rainbow(volatile struct LED_Setting_Tag* LED_Setting)
{
    uint8_t DisplayColor[LED_GEN2_MAX_LED_NUMBER][3];
    static uint32_t i;
    static uint32_t j;
    uint32_t deltaT;
    uint32_t TotalDuration;
    uint32_t CurrentTime;
    uint32_t NextTime;
    uint8_t ColorCursor1;

    /* Init Array */
    for(j = 0U; j < LED_Setting->LEDNum; j++)
    {
        for(i = 0U; i < 3U; i++)
        {
            DisplayColor[j][i] = 0U;
        }
    }

    /* Duration for one time effect */
    {
        uint32_t SpeedDivisor;

        SpeedDivisor = HDIV_Div(((int32_t)255 - (int32_t)LED_Setting->Speed), (int16_t)3);
        SpeedDivisor += 5U;
        TotalDuration = (uint32_t)HDIV_Div((60U * 1000U), (int16_t)SpeedDivisor);
    }

    /* Next LED time */
    NextTime = HDIV_Div((int32_t)TotalDuration, (int16_t)60);

    /* Current Time */
    CurrentTime = HDIV_Mod((int32_t)LED_Setting->TimeCounter, (int16_t)TotalDuration);

    /* Unit time for each color */
    deltaT = HDIV_Div((int32_t)TotalDuration, (int16_t)RainbowSize);

    /* Reset CountingTime */
    if(LED_Setting->TimeCounter >= TotalDuration)
    {
        LED_Setting->TimeCounter -= TotalDuration;
    }

    /* Mix Color */
    for(j = 0U; j < LED_Setting->LEDNum; j++)
    {
        if(CurrentTime >= TotalDuration)
        {
            CurrentTime -= TotalDuration;
        }

        if(CurrentTime >= (deltaT * RainbowSize))
        {
            /* Color Cursor */
            ColorCursor1 = 0U;

            for(i = 0U; i < 3U; i++)
            {
                DisplayColor[(uint32_t)LED_Setting->LEDNum - j - 1U][i] = RainbowColor[ColorCursor1][i];
            }
        }
        else
        {
            /* Color Cursor */
            uint8_t ColorCursor2;
            ColorCursor1 = (uint8_t)HDIV_Mod(HDIV_Div((int32_t)CurrentTime, (int16_t)deltaT), (int16_t)RainbowSize);
            ColorCursor2 = (uint8_t)HDIV_Mod(((int32_t)ColorCursor1 + (int32_t)1), (int16_t)RainbowSize);

            for(i = 0U; i < 3U; i++)
            {
                uint32_t Numerator1;
                uint32_t Numerator2;

                Numerator1 = (uint32_t)RainbowColor[ColorCursor1][i] * ((((uint32_t)ColorCursor1 + 1U) * deltaT) - CurrentTime);
                Numerator2 = (uint32_t)RainbowColor[ColorCursor2][i] * (CurrentTime - ((uint32_t)ColorCursor1 * deltaT));
                DisplayColor[(uint32_t)LED_Setting->LEDNum - j - 1U][i] = (uint8_t)(HDIV_Div(((int32_t)Numerator1 + (int32_t)Numerator2), (int16_t)deltaT));
            }
        }

        CurrentTime += NextTime;
    }

    /* Mapping Color to LED Format */
    /* Direction forward or backward */
    if(LED_Setting->Direction == (uint8_t)Dir_Forward)
    {
        Set_Array(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)DisplayColor, LED_Setting->Brightness);
    }
    else if(LED_Setting->Direction == (uint8_t)Dir_Backward)
    {
        Set_InverseArray(LED_Setting->LED_Data, LED_Setting->LEDNum, LED_Setting->LED_Offset, (uint8_t *)DisplayColor, LED_Setting->Brightness);
    }
    else
    {
        /* No action for other directions */
    }
}

/*@}*/ /* end of group LED_Control_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group LED_Control_Driver */

/*@}*/ /* end of group LLSI_Y_Cable_Library_Driver */
