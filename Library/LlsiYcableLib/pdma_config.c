/**************************************************************************//**
 * @file     pdma_config.c
 * @version  V3.00
 * @brief    PDMA configuration driver source file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2024 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#include "NuMicro.h"

/**
 * @brief       Clear PDMA channel request source selection
 *
 * @param[in]   u32Ch   The selected channel
 *
 * @return      None
 *
 * @details     This function clears the request source selection of the selected channel.
 */
void PDMA_SetREQSEL(uint32_t u32Ch)
{
    switch(u32Ch)
    {
        case 0:
            PDMA->REQSEL0_3 = (PDMA->REQSEL0_3 & ~PDMA_REQSEL0_3_REQSRC0_Msk);
            break;
        case 1:
            PDMA->REQSEL0_3 = (PDMA->REQSEL0_3 & ~PDMA_REQSEL0_3_REQSRC1_Msk);
            break;
        case 2:
            PDMA->REQSEL0_3 = (PDMA->REQSEL0_3 & ~PDMA_REQSEL0_3_REQSRC2_Msk);
            break;
        case 3:
            PDMA->REQSEL0_3 = (PDMA->REQSEL0_3 & ~PDMA_REQSEL0_3_REQSRC3_Msk);
            break;
        case 4:
            PDMA->REQSEL4_7 = (PDMA->REQSEL4_7 & ~PDMA_REQSEL4_7_REQSRC4_Msk);
            break;
        case 5:
            PDMA->REQSEL4_7 = (PDMA->REQSEL4_7 & ~PDMA_REQSEL4_7_REQSRC5_Msk);
            break;
        case 6:
            PDMA->REQSEL4_7 = (PDMA->REQSEL4_7 & ~PDMA_REQSEL4_7_REQSRC6_Msk);
            break;
        case 7:
            PDMA->REQSEL4_7 = (PDMA->REQSEL4_7 & ~PDMA_REQSEL4_7_REQSRC7_Msk);
            break;
        case 8:
            PDMA->REQSEL8_9 = (PDMA->REQSEL8_9 & ~PDMA_REQSEL8_9_REQSRC8_Msk);
            break;
        case 9:
            PDMA->REQSEL8_9 = (PDMA->REQSEL8_9 & ~PDMA_REQSEL8_9_REQSRC9_Msk);
        default:
            ;
    }
}