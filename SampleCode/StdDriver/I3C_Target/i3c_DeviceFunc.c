/**************************************************************************//**
 * @file     i3c_DeviceFunc.c
 * @version  V3.00
 * @brief    Functions for I3C Target Role.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2025 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "NuMicro.h"

#include "i3c_DeviceFunc.h"


uint8_t const       g_TgtSA[] = {I3C1_TGT_SA, I3C1_VT1_SA, I3C1_VT2_SA, 0x0, 0x0, 0x0, 0x0};
volatile uint32_t   g_I3CDevRx[I3C_DEVICE_RX_BUF_CNT], g_I3CDevTx[I3C_DEVICE_EXTTX_BUF_CNT];

I3C_DEVICE_T g_I3CDev =
{
    .port = (I3C_T *)I3C1,

    .device_role        = I3C_TARGET,
    .main_target_sa     = I3C1_TGT_SA,

    .target_index = 0,
    .target_count = 3,

    .is_HDR_cmd  = FALSE,
    .HDR_cmd     = 0x82,

    .is_HDRBT_cmd = FALSE,
    .HDRBT_cmd    = 0x01020304,

    .is_last_cmd = TRUE,

    .is_DB = FALSE,

    .tx_id  = I3C_TX_TID,
    .tx_len = 0,
    .tx_buf = (uint8_t *)g_I3CDevTx,
    .tx_buf_size = sizeof(g_I3CDevTx),

    .rx_len = 0,
    .rx_buf = (uint8_t *)g_I3CDevRx,
    .rx_buf_size = sizeof(g_I3CDevRx),

    .tgtRespQ[0].ErrSts = (uint8_t)I3C_TGTRESP_INITIAL_VALUE,
};


/**
  * @brief  The I3C1 default IRQ, declared in startup_nuc1264.c.
  */
void I3CS1_IRQHandler(void)
{
    I3C_IRQFunc(&g_I3CDev);
}

/**
  * @brief  Process I3C interrupt events.
  */
void I3C_IRQFunc(I3C_DEVICE_T *dev)
{
    volatile uint32_t int_sts;

    int_sts = dev->port->INTSTS;

    if (int_sts & I3C_INTSTS_RESPQ_READY)
    {
        /* Read-only */
        /* Read RESPQUE to clear I3C_INTSTS_RESPQ_READY */
        DGBINT("[ INT ] RESPQ_READY\n");

        if (dev->device_role == I3C_CONTROLLER)
        {
            dev->cmd_response = dev->port->RESPQUE;
        }
        else
        {
            /* Get Target's response by Controller Write operation */
            I3C_TgtRecv(dev);
        }
    }


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /* For Target role */
    if (int_sts & I3C_INTSTS_CCC_UPDATED)
    {
        dev->port->INTSTS  = I3C_INTSTS_CCC_UPDATED;
        dev->intsts       |= I3C_INTSTS_CCC_UPDATED;
        DGBINT("[ INT ] CCC_UPDATED\n");

        if (!((int_sts & I3C_INTSTS_DA_ASSIGNED) || (int_sts & I3C_INTSTS_GRPDA_ASSIGNED)))
        {
            /* Process CCC updated events */
            I3C_TgtHandleIntSts(dev);
        }
    }

    if (int_sts & I3C_INTSTS_DA_ASSIGNED)
    {
        dev->port->INTSTS = I3C_INTSTS_DA_ASSIGNED;
        dev->intsts      |= I3C_INTSTS_DA_ASSIGNED;
        DGBINT("[ INT ] DA_ASSIGNED\n");

        /* Dump Target's Main and Vitrual address */
        I3C_TgtHandleIntSts(dev);
    }

    if (int_sts & I3C_INTSTS_GRPDA_ASSIGNED)
    {
        dev->port->INTSTS = I3C_INTSTS_GRPDA_ASSIGNED;
        dev->intsts      |= I3C_INTSTS_GRPDA_ASSIGNED;
        DGBINT("[ INT ] GRPDA_ASSIGNED\n");

        /* Dump Target's Group address */
        I3C_TgtHandleIntSts(dev);
    }

    if (int_sts & I3C_INTSTS_READ_REQUEST)
    {
        dev->port->INTSTS = I3C_INTSTS_READ_REQUEST;
        DGBINT("[ INT ] READ_REQUEST\n");
    }

    if (int_sts & I3C_INTSTS_IBI_UPDATED)
    {
        dev->port->INTSTS = I3C_INTSTS_IBI_UPDATED;
        dev->intsts      |= I3C_INTSTS_IBI_UPDATED;
        DGBINT("[ INT ] IBI_UPDATED\n");
    }

    if (int_sts & I3C_INTSTS_START_DETECTED)
    {
        dev->port->INTSTS = I3C_INTSTS_START_DETECTED;
        //DGBINT("[ INT ] START_DETECTED\n");
    }

    if (int_sts & I3C_INTSTS_TGTRST_DETECTED)
    {
        dev->port->INTSTS = I3C_INTSTS_TGTRST_DETECTED;
        DGBINT("[ INT ] TGTRST_DETECTED\n");
    }

    if (int_sts & I3C_INTSTS_SDA_RELEASED)
    {
        dev->port->INTSTS = I3C_INTSTS_SDA_RELEASED;
        DGBINT("[ INT ] SDA_RELEASED\n");
    }

    if (int_sts & I3C_INTSTS_EXTCMD_FINISHED)
    {
        dev->intsts |= I3C_INTSTS_EXTCMD_FINISHED;
        /* Read-only */
        /* Read EXTCMDVLD to clear I3C_INTSTS_EXTCMD_FINISHED */
        DGBINT("[ INT ] EXTCMD_FINISHED\n");

        /* Get Target Extended Transfer Command result by Controller Read operation*/
        I3C_TgtGetSendResult(dev);
    }

    if (int_sts & I3C_INTSTS_EXTCMD_TX_EMPTY_THLD)
    {
        /* Read-only */
        //DGBINT("[ INT ] EXTCMD_TX_EMPTY_THLD\n");
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (int_sts & I3C_INTSTS_RX_THLD)
    {
        /* Read-only */
        //DGBINT("[ INT ] RX_THLD\n");
    }

    if (int_sts & I3C_INTSTS_TRANSFER_ERR)
    {
        dev->port->INTSTS = I3C_INTSTS_TRANSFER_ERR;
        DGBINT("[ INT ] TRANSFER_ERR\n");

        I3C_TgtHandleTransErr(dev);
    }

    DGBINT("[ INT ] status: 0x%08x -> 0x%08x\n\n", int_sts, dev->port->INTSTS);
}

/**
  * @brief  Initialize I3C device role according to DEVICE_CONTROLLER_ROLE in i3c_cfg.h.
  */
void I3C_Init(I3C_DEVICE_T *dev)
{
    /* Enable I3C module clock */
    CLK_EnableModuleClock(I3CS1_MODULE);

    SYS_ResetModule(I3CS1_RST);

    dev->engclk = SystemCoreClock;
    dev->irq_enable = TRUE;

    if (DA_ASSIGNED_MODE == 1)
    {
        dev->target_daa_mode = I3C_SUPPORT_IMMEDIATE_HJ;
    }
    else if (DA_ASSIGNED_MODE == 2)
    {
        dev->target_daa_mode = I3C_SUPPORT_ADAPTIVE_HJ;
    }
    else
    {
        dev->target_daa_mode = I3C_SUPPORT_ENTDAA;
    }

    if (I3C_DeviceInit(dev) != I3C_STS_NO_ERR)
    {
        printf("\n# ERROR - I3C_DeviceInit\n\n");

        while (1) {}
    }

    /* Configure MID and PID for Main Target */
    dev->port->SLVMID = I3C1_TGT_MID;
    dev->port->SLVPID = I3C1_TGT_PID;

    /* Enable Virtual Target 1 and confogure MID and PID */
    dev->port->VTGTCFG[0].ADDR = (I3CS_VTGTADDR_ENABLE_Msk | (I3CS_VTGTADDR_SAVALID_Msk | (I3C1_VT1_SA << I3CS_VTGTADDR_SADDR_Pos)));
    dev->port->VTGTCFG[0].MID = I3C1_VT1_MID;
    dev->port->VTGTCFG[0].PID = I3C1_VT1_PID;

    /* Enable Virtual Target 2 and confogure MID and PID */
    dev->port->VTGTCFG[1].ADDR = (I3CS_VTGTADDR_ENABLE_Msk | (I3CS_VTGTADDR_SAVALID_Msk | (I3C1_VT2_SA << I3CS_VTGTADDR_SADDR_Pos)));
    dev->port->VTGTCFG[1].MID = I3C1_VT2_MID;
    dev->port->VTGTCFG[1].PID = I3C1_VT2_PID;
    dev->intsts = dev->port->INTSTS;

    if (dev->irq_enable)
    {
        NVIC_EnableIRQ(I3CS1_IRQn);
    }
    else
    {
        NVIC_DisableIRQ(I3CS1_IRQn);
    }

    I3C_Enable(dev->port);
}

/**
  * @brief  Send In-Band Interrupt Request to Controller, used for Target Role.
  */
int32_t  I3C_FuncIBIRequest(I3C_DEVICE_T *dev, uint32_t mdb, uint32_t payload, uint32_t len)
{
    int32_t iRet = -1;

    if (!I3C_IS_DA_VALID(dev->port))
    {
        printf("\nTarget device isn't in I3C mode. Please enter to I3C mode first.\n\n");
        return iRet;
    }

    printf("Target issue IBI request to Controller ...\n");
    dev->target_index = 0; // Use main Target
    dev->ibi_type     = I3C_IBI_TYPE_TIR;
    dev->ibi_MDB      = mdb;
    dev->ibi_len      = len;
    dev->ibi_payload  = payload;

    if (I3C_TgtIssueIBI(dev) != I3C_STS_NO_ERR)
    {
        printf("\tError in IBI request\n");
        return iRet;
    }

    return I3C_STS_NO_ERR;
}
