/**************************************************************************//**
 * @file     pdma_config.c
 * @version  V3.00
 * @brief    PDMA configuration driver source file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2026 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#include "NuMicro.h"
#include "global_variable.h"

/** @addtogroup LLSI_Y_Cable_Library_Driver LLSI Y-cable Library Driver
  @{
*/

/** @addtogroup PDMA_Config_Driver PDMA Config Driver
  @{
*/

/** @addtogroup PDMA_Config_EXPORTED_FUNCTIONS PDMA Config Exported Functions
  @{
*/

/**
 * @brief      PDMA Open
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Mask Channel enable bits.
 * @return     None
 * @details    This function enable the PDMA channels.
 */
void PDMA_Open(uint32_t u32Mask)
{
    uint32_t i;

    for(i = 0UL; i < (uint32_t)PDMA_CH_MAX; i++)
    {
        if((1UL << i) & u32Mask)
        {
            PDMA->DSCT[i].CTL = 0UL;
        }
    }

    PDMA->CHCTL |= u32Mask;
}

/**
 * @brief      PDMA Close
 * @param[in]  pdma The pointer of the specified PDMA module
 * @return     None
 * @details    This function disable all PDMA channels.
 */
void PDMA_Close(void)
{
    PDMA->CHCTL = 0UL;
}

/**
 * @brief      Set PDMA Transfer Count
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @param[in]  u32Width Data width. Valid values are
 *               - \ref PDMA_WIDTH_8
 *               - \ref PDMA_WIDTH_16
 *               - \ref PDMA_WIDTH_32
 * @param[in]  u32TransCount Transfer count
 * @return     None
 * @details    This function set the selected channel data width and transfer count.
 */
void PDMA_SetTransferCnt(uint32_t u32Ch, uint32_t u32Width, uint32_t u32TransCount)
{
    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    PDMA->DSCT[u32Ch].CTL &= ~(PDMA_DSCT_CTL_TXCNT_Msk | PDMA_DSCT_CTL_TXWIDTH_Msk);
    PDMA->DSCT[u32Ch].CTL |= (u32Width | ((u32TransCount - 1UL) << PDMA_DSCT_CTL_TXCNT_Pos));
}

/**
 * @brief      Set PDMA Transfer Address
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @param[in]  u32SrcAddr Source address
 * @param[in]  u32SrcCtrl Source control attribute. Valid values are
 *               - \ref PDMA_SAR_INC
 *               - \ref PDMA_SAR_FIX
 * @param[in]  u32DstAddr destination address
 * @param[in]  u32DstCtrl destination control attribute. Valid values are
 *               - \ref PDMA_DAR_INC
 *               - \ref PDMA_DAR_FIX
 * @return     None
 * @details    This function set the selected channel source/destination address and attribute.
 */
void PDMA_SetTransferAddr(uint32_t u32Ch, uint32_t u32SrcAddr, uint32_t u32SrcCtrl, uint32_t u32DstAddr, uint32_t u32DstCtrl)
{
    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    PDMA->DSCT[u32Ch].SA = u32SrcAddr;
    PDMA->DSCT[u32Ch].DA = u32DstAddr;
    PDMA->DSCT[u32Ch].CTL &= ~(PDMA_DSCT_CTL_SAINC_Msk | PDMA_DSCT_CTL_DAINC_Msk);
    PDMA->DSCT[u32Ch].CTL |= (u32SrcCtrl | u32DstCtrl);
}

/**
 * @brief      Set PDMA Transfer Mode
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @param[in]  u32Peripheral The selected peripheral. Valid values are
 *               - \ref PDMA_LLSI0_TX
 *               - \ref PDMA_LLSI1_TX
 *               - \ref PDMA_LLSI2_TX
 *               - \ref PDMA_LLSI3_TX
 *               - \ref PDMA_LLSI4_TX
 *               - \ref PDMA_LLSI5_TX
 *               - \ref PDMA_LLSI6_TX
 *               - \ref PDMA_LLSI7_TX
 *               - \ref PDMA_LLSI8_TX
 *               - \ref PDMA_LLSI9_TX
 * @param[in]  u32ScatterEn Scatter-gather mode enable
 * @param[in]  u32DescAddr Scatter-gather descriptor address
 * @return     None
 * @details    This function set the selected channel transfer mode. Include peripheral setting.
 */
void PDMA_SetTransferMode(uint32_t u32Ch, uint32_t u32Peripheral, uint32_t u32ScatterEn, uint32_t u32DescAddr)
{
    __IO uint32_t *reg = &(PDMA->REQSEL0_3);

    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    if(u32ScatterEn)
    {
        PDMA->DSCT[u32Ch].NEXT = u32DescAddr - (PDMA->SCATBA);
        PDMA->DSCT[u32Ch].CTL = (PDMA->DSCT[u32Ch].CTL & ~PDMA_DSCT_CTL_OPMODE_Msk) | PDMA_OP_SCATTER;
    }
    else
    {
        PDMA->DSCT[u32Ch].CTL = (PDMA->DSCT[u32Ch].CTL & ~PDMA_DSCT_CTL_OPMODE_Msk) | PDMA_OP_BASIC;
    }

    /* Select peripheral for the channel */
    reg[u32Ch / 4U] = (reg[u32Ch / 4U] & ~(PDMA_REQSEL0_3_REQSRC0_Msk << ((u32Ch % 4U) * 8U))) | (u32Peripheral << ((u32Ch % 4U) * 8U));
}

/**  
  * @brief  Clear the PDMA request source selection for the specified channel.  
  * @param[in]  pdma The pointer of the specified PDMA module.  
  * @param[in]  u32Ch The selected channel. It could be 0 ~ (PDMA_CH_MAX - 1).  
  * @return None  
  * @details This function clears the PDMA request source selection register for  
  *          the specified channel by masking out the corresponding request source  
  *          bit field in the REQSELn register. The request source selection  
  *          register is selected based on the channel number as follows:  
  *            - Channel 0 ~ 3:  REQSEL0_3  
  *            - Channel 4 ~ 7:  REQSEL4_7  
  *            - Channel 8 ~ 9: REQSEL8_9
  * @note  If u32Ch is greater than or equal to PDMA_CH_MAX, this function  
  *        will return without performing any operation.  
  */
void PDMA_SetREQSEL(uint32_t u32Ch)
{
    __IO uint32_t *reg = &(PDMA->REQSEL0_3);

    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    reg[u32Ch / 4U] = (reg[u32Ch / 4U] & ~(PDMA_REQSEL0_3_REQSRC0_Msk << ((u32Ch % 4U) * 8U)));
}

/**
 * @brief      Set PDMA Burst Type and Size
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @param[in]  u32BurstType Burst mode or single mode. Valid values are
 *                - \ref PDMA_REQ_SINGLE
 *                - \ref PDMA_REQ_BURST
 * @param[in]  u32BurstSize Set the size of burst mode. Valid values are
 *               - \ref PDMA_BURST_128
 *               - \ref PDMA_BURST_64
 *               - \ref PDMA_BURST_32
 *               - \ref PDMA_BURST_16
 *               - \ref PDMA_BURST_8
 *               - \ref PDMA_BURST_4
 *               - \ref PDMA_BURST_2
 *               - \ref PDMA_BURST_1
 * @return     None
 * @details    This function set the selected channel burst type and size.
 */
void PDMA_SetBurstType(uint32_t u32Ch, uint32_t u32BurstType, uint32_t u32BurstSize)
{
    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    PDMA->DSCT[u32Ch].CTL &= ~(PDMA_DSCT_CTL_TXTYPE_Msk | PDMA_DSCT_CTL_BURSIZE_Msk);
    PDMA->DSCT[u32Ch].CTL |= (u32BurstType | u32BurstSize);
}

/**
 * @brief      Enable timeout function
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Mask Channel enable bits.
 * @return     None
 * @details    This function enable timeout function of the selected channel(s).
 */
void PDMA_EnableTimeout(uint32_t u32Mask)
{
    PDMA->TOUTEN |= u32Mask;
}

/**
 * @brief      Disable timeout function
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Mask Channel enable bits.
 * @return     None
 * @details    This function disable timeout function of the selected channel(s).
 */
void PDMA_DisableTimeout(uint32_t u32Mask)
{
    PDMA->TOUTEN &= ~u32Mask;
}

/**
 * @brief      Set PDMA Timeout Count
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel,
 * @param[in]  u32OnOff Enable/disable time out function
 * @param[in]  u32TimeOutCnt Timeout count
 * @return     None
 * @details    This function set the timeout count.
 */
void PDMA_SetTimeOut(uint32_t u32Ch, uint32_t u32OnOff, uint32_t u32TimeOutCnt)
{
    __IO uint32_t *reg = &(PDMA->TOC0_1);

    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    /* Set timeout for the channel */
    reg[u32Ch / 2U] = (reg[u32Ch / 2U] & ~(PDMA_TOC0_1_TOC0_Msk << ((u32Ch % 2U) * 16U))) | (u32TimeOutCnt << ((u32Ch % 2U) * 16U));

    if(u32OnOff)
    {
        PDMA->TOUTEN |= (1UL << u32Ch);
    }
    else
    {
        PDMA->TOUTEN &= ~(1UL << u32Ch);
    }
}

/**
 * @brief      Trigger PDMA
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @return     None
 * @details    This function trigger the selected channel.
 */
void PDMA_Trigger(uint32_t u32Ch)
{
    uint32_t u32Sel;
    volatile uint32_t const *reg = &(PDMA->REQSEL0_3);

    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    /* Get peripheral of the channel */
    u32Sel = (reg[u32Ch / 4U] >> ((u32Ch % 4U) * 8U)) & PDMA_REQSEL0_3_REQSRC0_Msk;

    /* Software trigger only valid for memory to memory transfer */
    if(u32Sel == PDMA_MEM)
    {
        PDMA->SWREQ = (1UL << u32Ch);
    }
}

/**
 * @brief      Enable Interrupt
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @param[in]  u32Mask The Interrupt Type. Valid values are
 *               - \ref PDMA_INT_TRANS_DONE
 *               - \ref PDMA_INT_TEMPTY
 *               - \ref PDMA_INT_TIMEOUT
 * @return     None
 * @details    This function enable the selected channel interrupt.
 */
void PDMA_EnableInt(uint32_t u32Ch, uint32_t u32Mask)
{
    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    if(u32Mask & PDMA_INT_TRANS_DONE)
    {
        PDMA->INTEN |= (1UL << u32Ch);
    }
    if(u32Mask & PDMA_INT_TEMPTY)
    {
        PDMA->DSCT[u32Ch].CTL &= ~PDMA_DSCT_CTL_TBINTDIS_Msk;
    }
    if(u32Mask & PDMA_INT_TIMEOUT)
    {
        PDMA->TOUTIEN |= (1UL << u32Ch);
    }
}

/**
 * @brief      Disable Interrupt
 * @param[in]  pdma The pointer of the specified PDMA module
 * @param[in]  u32Ch The selected channel
 * @param[in]  u32Mask The Interrupt Type. Valid values are
 *               - \ref PDMA_INT_TRANS_DONE
 *               - \ref PDMA_INT_TEMPTY
 *               - \ref PDMA_INT_TIMEOUT
 * @return     None
 * @details    This function disable the selected channel interrupt.
 * @note       The transfer done interrupt is disabled when table empty interrupt is disabled(PDMA_INT_TEMPTY).
 */
void PDMA_DisableInt(uint32_t u32Ch, uint32_t u32Mask)
{
    if(u32Ch >= PDMA_CH_MAX)
    {
        return;
    }

    if(u32Mask & PDMA_INT_TRANS_DONE)
    {
        PDMA->INTEN &= ~(1UL << u32Ch);
    }
    if(u32Mask & PDMA_INT_TEMPTY)
    {
        PDMA->DSCT[u32Ch].CTL |= PDMA_DSCT_CTL_TBINTDIS_Msk;
    }
    if(u32Mask & PDMA_INT_TIMEOUT)
    {
        PDMA->TOUTIEN &= ~(1UL << u32Ch);
    }
}

/*@}*/ /* end of group PDMA_Config_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group PDMA_Config_Driver */

/*@}*/ /* end of group LLSI_Y_Cable_Library_Driver */
