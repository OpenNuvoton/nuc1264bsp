/**************************************************************************//**
 * @file     i3c_TargetRole.c
 * @version  V3.00
 * @brief    Functions for I3C Target Role.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2026 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "NuMicro.h"

#include "i3c_DeviceFunc.h"


/*---------------------------------------------------------------------------------------------------------*/
/* Functions and variables declaration                                                                     */
/*---------------------------------------------------------------------------------------------------------*/
static void     SystemEnterToPowerDown(void);
static void     DumpCurrentTargetInfo(I3C_DEVICE_T *dev);
static int32_t  ParseTGTReceiveData(I3C_DEVICE_T *dev);
static void     ExecTGTOperation(I3C_DEVICE_T *dev);


/**
  * @brief  Enter to Normal Power-down mode (NPD).
  */
static void SystemEnterToPowerDown(void)
{
    uint32_t u32TimeOutCnt;
    
    /* Set Power-down mode */
    CLK_PowerDown();

    printf("\n[ System enter to Power-down mode ]\n\n");
    
    /* Check if all the debug messages are finished */
    u32TimeOutCnt = SystemCoreClock; /* 1 second time-out */
    while (u32TimeOutCnt--)
    {
        if (UART_IS_TX_EMPTY(DEBUG_PORT) == 1UL)
            break;
    }

    /* Enter to Power-down mode */
    CLK_PowerDown();

    /* Wake-up from Address Matched */
    printf("\n[ Wake-up completed ]\n\n");
    /* Check if all the debug messages are finished */
    u32TimeOutCnt = SystemCoreClock; /* 1 second time-out */
    while (u32TimeOutCnt--)
    {
        if (UART_IS_TX_EMPTY(DEBUG_PORT) == 1UL)
            break;
    }
}

/**
  * @brief  Dump current Target's Info.
  */
static void DumpCurrentTargetInfo(I3C_DEVICE_T *dev)
{
    volatile uint32_t i;
    
    printf("\nCurrent Target works at %s mode.\n", ((uint32_t)I3C_IS_DA_VALID(dev->port) ? "I3C" : "I2C"));

    if (I3C_IS_DA_VALID(dev->port))
    {
        printf("\t - Main DADDR     = 0x%02x \n", (uint8_t)I3C_GET_I3C_DA(dev->port));

        /* Virtual Target 0~1 Address  */
        for (i = 0; i < I3C_VIRTUAL_TGT_CNT; i++)
        {
            if (dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_ENABLE_Msk)
            {
                if (dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_DAVALID_Msk)
                {
                    printf("\t - VT-%d DADDR     = 0x%02x \n", i, ((uint32_t)(dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_DADDR_Msk) >> I3CS_VTGTADDR_DADDR_Pos));
                }
            }
        }

        /* Group Address 0~3 */
        for (i = 0; i < I3C_GROUP_TGT_CNT; i++)
        {
            if ((dev->port->GRPASTS[i] & (0x1F << I3CS_GRPASTS_GRPAVLD0_Pos)) != 0)
            {
                printf("\t - GP-%d DADDR     = 0x%02x \n", i, (uint8_t)(dev->port->GRPASTS[i] & I3CS_GRPASTS_GRPADDR_Msk));
            }
        }
    }
    else
    {
        printf("\t - Main SADDR     = 0x%02x \n", (uint8_t)I3C_GET_I2C_SA(dev->port));

        /* Virtual Target 0~1 Address  */
        for (i = 0; i < I3C_VIRTUAL_TGT_CNT; i++)
        {
            if (dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_ENABLE_Msk)
            {
                if (dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_SAVALID_Msk)
                {
                    printf("\t - VT-%d SADDR     = 0x%02x \n", i, ((uint32_t)(dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_SADDR_Msk) >> I3CS_VTGTADDR_SADDR_Pos));
                }
            }
        }
    }

    printf("\n");
}

/**
  * @brief  Polling a specified char for Target operation.
  */
static void ExecTGTOperation(I3C_DEVICE_T *dev)
{
    char mode;

    if ((DEBUG_PORT->FIFOSTS & UART_FIFOSTS_RXEMPTY_Msk) == 0U)
    {
        mode = (char)DEBUG_PORT->DAT;

        switch (mode)
        {
            case 'P':
                SystemEnterToPowerDown();
                break;

            case 'I':
                I3C_FuncIBIRequest(dev, 0xB, 0xB4B3B2B1, 4);
                break;

            default:
                printf("\n");
                printf("[P] Enter to Power Down Mode \n");
                printf("[I] Perform In-Band Interrupt Request \n");
            
                /* Dump Target Info. */
                DumpCurrentTargetInfo(dev);
                break;
        }
    }
}

static int32_t ParseTGTReceiveData(I3C_DEVICE_T *dev)
{
    volatile uint32_t i;
    uint8_t RespQSts, TID, RxLen, IsCCCWrite, CmdSize, CCCCode;
    uint8_t *pu8Data;
    RespQSts = dev->tgtRespQ[0].ErrSts; /* Parse from I3C_TgtRecv(...) */

    if (RespQSts != (uint8_t)I3C_TGTRESP_INITIAL_VALUE)
    {
        dev->tgtRespQ[0].ErrSts = (uint8_t)I3C_TGTRESP_INITIAL_VALUE;
        TID        = dev->tgtRespQ[0].TargetID;
        RxLen      = dev->tgtRespQ[0].RxBufLen;
        IsCCCWrite = dev->tgtRespQ[0].IsCCCWrite;
        CmdSize    = dev->tgtRespQ[0].CmdSize;
        CCCCode    = dev->tgtRespQ[0].CmdCCC;
        pu8Data    = (uint8_t *)(dev->tgtRespQ[0].RxBufAddr);

        if (RespQSts == I3C_STS_NO_ERR)
        {
            //printf("[ CCC/CMD word: 0x%x ]\n", dev->tgtRespQ[0].CmdWord);
            printf("*** [ Resp for %s Write - ",
                   (IsCCCWrite == 1) ? "CCC" : (CmdSize == 0) ? "Private" : \
                   (CCCCode == 0x20U) ? "HDR-DDR" : "UNDEF");

            for (i = 0; i < (I3C_MAIN_TGT_CNT + I3C_VIRTUAL_TGT_CNT + I3C_GROUP_TGT_CNT); i++)
            {
                if (TID == (1 << i))
                {
                    TID = i;

                    if (TID == 0)
                    {
                        printf("Main Target ] ***\n");
                    }
                    else
                    {
                        printf("Virtual Target %d ] ***\n", i);
                    }

                    break;
                }
            }

            if (i >= (I3C_MAIN_TGT_CNT + I3C_VIRTUAL_TGT_CNT + I3C_GROUP_TGT_CNT))
            {
                printf("BroadCast ] *** (%d)\n", TID);
            }

            if (RxLen == 0)
            {
                printf("\n");
                return 0;
            }

            printf("Read %d-bytes: \n\t", RxLen);
            pu8Data = (uint8_t *)(dev->tgtRespQ[0].RxBufAddr);

            for (i = 0; i < RxLen; i++)
            {
                printf("%02x ", pu8Data[i]);
            }

            printf("\n\n");

            /* TODO: check if IsCCCWrite command */
            if (IsCCCWrite == 1)
            {
                return 0;
            }

            /* Prepare Target transfer data for Controller Read operation */
            memcpy((uint8_t *)dev->tx_buf, pu8Data, RxLen);
            dev->target_index  = TID;   // Target index, valid: 0~4
            dev->target_extcmd = TID;   // Ext cmd index, valid: 0~7
            dev->tx_len        = RxLen; // byte count
            dev->ccc_code      = CCCCode;

            if (dev->ccc_code == 0x20U)
            {
                dev->is_HDR_cmd = TRUE;
            }

            dev->is_HDRBT_cmd = FALSE;

            /* Push data to Extend Command Data Buffer */
            I3C_TgtSend(dev);
        }
        else
        {
            printf("\n*** [ Resp error status  0x%x ] ***\n\n", RespQSts);
            I3C_TgtHandleTransErr(dev);
        }
    }

    return 0;
}

/**
  * @brief  Run in I3C Target Role.
  */
void I3C_TargetRole(I3C_DEVICE_T *dev, uint32_t u32IsInit)
{
    volatile uint32_t i;

    if (u32IsInit == 1)
    {
        /* Initialize the device as I3C Target Role */
        /* Initializes the I3C device */
        I3C_Init(dev);
    }
    else
    {
        /* Device has switched to I3C Target Role */
        printf("\n*** Switched to Target Role ***\n\n");
        dev->device_role = I3C_TARGET;

        /* Dump Target Info. */
        DumpCurrentTargetInfo(dev);
    }

    while (1)
    {
        if (dev->intsts != 0)
        {
            if ((dev->intsts & (I3C_INTSTS_DA_ASSIGNED | I3C_INTSTS_GRPDA_ASSIGNED | I3C_INTSTS_CCC_UPDATED)) == I3C_INTSTS_CCC_UPDATED)
            {
                dev->intsts &= ~I3C_INTSTS_CCC_UPDATED;
                
                printf("# CCC Updated Info.\n");
                printf("\t- MWL to 0x%04x\n",
                       (uint32_t)((dev->port->SLVMXLEN & I3CS_SLVMXLEN_MWL_Msk) >> I3CS_SLVMXLEN_MWL_Pos));
                printf("\t- MRL to 0x%04x. IBI Payload Size %d.\n",
                       (uint32_t)((dev->port->SLVMXLEN & I3CS_SLVMXLEN_MRL_Msk) >> I3CS_SLVMXLEN_MRL_Pos),
                       (uint32_t)((dev->port->DEVCTL & I3CS_DEVCTL_IBIPSIZE_Msk) >> I3CS_DEVCTL_IBIPSIZE_Pos));
                printf("\t- ENTAS %d\n", (uint32_t)((dev->port->SLVEVNTS & I3CS_SLVEVNTS_ACTSTSTS_Msk) >> I3CS_SLVEVNTS_ACTSTSTS_Pos));
                printf("\t- HJEN  %d\n", (uint32_t)((dev->port->SLVEVNTS & I3CS_SLVEVNTS_HJEN_Msk) >> I3CS_SLVEVNTS_HJEN_Pos));
                printf("\t- SIREN %d\n", (uint32_t)((dev->port->SLVEVNTS & I3CS_SLVEVNTS_SIREN_Msk) >> I3CS_SLVEVNTS_SIREN_Pos));
                printf("\n");
            }

            if (dev->intsts & I3C_INTSTS_GRPDA_ASSIGNED)
            {
                dev->intsts &= ~I3C_INTSTS_GRPDA_ASSIGNED;
                
                /* Dump Target Info. */
                DumpCurrentTargetInfo(dev);
            }

            if (dev->intsts & I3C_INTSTS_DA_ASSIGNED)
            {                
                dev->intsts &= ~I3C_INTSTS_DA_ASSIGNED;
                
                /* Dump Target Info. */
                DumpCurrentTargetInfo(dev);
            }

            if (dev->intsts & I3C_INTSTS_IBI_UPDATED)
            {
                dev->intsts &= ~I3C_INTSTS_IBI_UPDATED;
                printf("# IBI UPDATED completed.\n\n");
            }

            if (dev->intsts & I3C_INTSTS_EXTCMD_FINISHED)
            {
                dev->port->INTSTS = I3C_INTSTS_EXTCMD_FINISHED;

                for (i = 0; i < I3C_DEVICE_EXTCMD_CNT; i++)
                {
                    /* Check if valid finished cmd */
                    if (dev->extcmdsts & (1 << i))
                    {
                        uint8_t tgt, ccc;
                        tgt = ((dev->port->EXTCMD[i].WORD1 & I3C_TGTCMDW1_ADDRIDX_Msk) >> I3C_TGTCMDW1_ADDRIDX_Pos);
                        ccc = ((dev->port->EXTCMD[i].WORD2 & I3C_TGTCMDW2_CCCHEAD_Msk) >> I3C_TGTCMDW2_CCCHEAD_Pos);

                        /* Check if CCC Direct Read Command finished */
                        if (dev->port->EXTCMD[i].WORD1 & I3C_TGTCMDW1_CCC_Msk)
                        {
                            printf("# Target-%d transmit CCC-0x%02x finished.\n\n", tgt, ccc);

                            /* Prepare CCC response data */
                            if ((dev->port->EXTCMD[i].WORD2 & I3C_TGTCMDW2_CCCHEAD_Msk))
                            {
                                printf("# TODO: Prepare CCC response data. (Target-%d).\n\n", tgt);
                            }
                        }
                        else
                        {
                            printf("# Target-%d transmit data finished.\n\n", tgt);
                        }
                    }
                }
            }

            dev->intsts = 0;
        }

        /* Parsing Target receiving data */
        ParseTGTReceiveData(dev);
        
        /* Polling a specified char for Target operation */
        ExecTGTOperation(dev);
    }
}
