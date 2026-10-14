/**************************************************************************//**
 * @file     i3c.c
 * @version  V1.00
 * @brief    I3C driver source file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2026 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include "NuMicro.h"


/** @cond HIDDEN_SYMBOLS */
#ifndef I3C_DrvMsg
#define UNUSED(x)   (void)(x)
static void _I3C_DrvMsg(const char *format, ...);

/* Empty Function */
static void _I3C_DrvMsg(const char *format, ...)
{
    UNUSED(format);
}

#define I3C_DrvMsg _I3C_DrvMsg
#endif
/** @endcond HIDDEN_SYMBOLS */


/** @addtogroup Standard_Driver Standard Driver
  @{
*/

/** @addtogroup I3C_Driver I3C Driver
  @{
*/

/** @addtogroup I3C_EXPORTED_FUNCTIONS I3C Exported Functions
  @{
*/


/**
  * @brief      Initialize I3C Device Type
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     I3C_STS_NO_ERR          No error
  * @retval     I3C_STS_INVALID_INPUT   Invalid input parameter
  *
  * @details    This function is used to initial I3C device type.
  * @note       This function must be called before I3C communication.
  *
  */
int32_t I3C_DeviceInit(I3C_DEVICE_T *dev)
{
    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return I3C_STS_INVALID_INPUT;
    }

    /* Response buffer threshold */
    dev->port->QUETHCTL = (0UL << I3CS_QUETHCTL_RESPTH_Pos);
    /* Rx receive threshold */
    dev->port->DBTHCTL  = (0UL << I3CS_DBTHCTL_RXTH_Pos);
    /* Rx start threshold */
    dev->port->DBTHCTL |= (0UL << I3CS_DBTHCTL_RXSTATH_Pos);

    /* Clear all interrupt status */
    dev->port->INTSTS = 0xFFFFFFFFUL;

    /* Enable all interrupt status */
    dev->port->INTSTSEN = ~0UL;
    /* Enable specified interrupt signal */
    dev->port->INTEN = (I3C_INTEN_RESPQ_READY  | I3C_INTEN_CCC_UPDATED   | I3C_INTEN_DA_ASSIGNED |
                        I3C_INTEN_TRANSFER_ERR   | I3C_INTEN_READ_REQUEST  | I3C_INTEN_IBI_UPDATED |
                        I3C_INTEN_TGTRST_DETECTED | I3C_INTEN_GRPDA_ASSIGNED | I3C_INTEN_EXTCMD_FINISHED);

    /* Configure related bus timings, SCL clock */
    if (dev->engclk == 0UL)
    {
        return I3C_STS_INVALID_INPUT;
    }

    I3C_BusClkConfig(dev);

    if (dev->device_role == I3C_TARGET)
    {
        if (dev->main_target_sa != 0U)
        {
            /* Program Statis Address for Target */
            dev->port->DEVADDR |= (I3CS_DEVADDR_SAVALID_Msk | (dev->main_target_sa << I3CS_DEVADDR_SA_Pos));
            dev->target_sa[0] = dev->main_target_sa;
        }

        /* Select the Target ability for enter I3C mode */
        if (dev->target_daa_mode == I3C_SUPPORT_ENTDAA)
        {
            /* HJEN disabled: Target supports ENTDAA CCC */
            dev->port->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;
            dev->port->SLVEVNTS &= ~I3CS_SLVEVNTS_HJEN_Msk;
        }
        else if (dev->target_daa_mode == I3C_SUPPORT_ADAPTIVE_HJ)
        {
            /* Both ADAPTIVE and HJEN enabled: Target generates a Hot-Join request until receive I3C header 7'h7E on the bus */
            dev->port->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;
            dev->port->SLVEVNTS |= I3CS_SLVEVNTS_HJEN_Msk;
        }
        else if (dev->target_daa_mode == I3C_SUPPORT_IMMEDIATE_HJ)
        {
            /* Only HJEN enabled: Target generates a Hot-Join request immediately */
            dev->port->DEVCTL &= ~I3CS_DEVCTL_ADAPTIVE_Msk;
            dev->port->SLVEVNTS |= I3CS_SLVEVNTS_HJEN_Msk;
        }
        else
        {
            /* HJEN disabled: Target supports ENTDAA CCC */
            dev->port->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;
            dev->port->SLVEVNTS &= ~I3CS_SLVEVNTS_HJEN_Msk;
        }

        /* Enable GETMXDS CCC response */
        dev->port->SLVCHAR |= I3CS_SLVCHAR_MXDSLIMT_Msk;
    }
    else
    {
        return I3C_STS_INVALID_INPUT;
    }

    return I3C_STS_NO_ERR;
}

/**
  * @brief      Configure Bus Timing
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @details    This function is used to configure I3C bus timing.
  *
  */
void I3C_BusClkConfig(I3C_DEVICE_T *dev)
{
    volatile uint32_t count;
    volatile float fcount;

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL) || (dev->engclk == 0UL))
    {
        return;
    }

    /*  Bus Idle Timing ~ 200us */
    fcount = ((float)200UL * dev->engclk) / (float)1000000UL;
    count = (uint32_t)fcount;
    if (count == 0UL)
    {
        count = 0x50;
    }
    dev->port->BUSIDLET = count;

    /* Bus Available(1.0us) Timing ~ 1.0us */
    fcount = ((float)1UL * dev->engclk) / (float)1000000UL;
    count = (uint32_t)fcount;
    if (count == 0UL)
    {
        count = 0x50;
    }
    dev->port->BUSFAT = (count << I3CS_BUSFAT_AVAILTC_Pos);
}

/**
  * @brief      Show Present State Information
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @details    This function is used to show present state information of I3C device.
  * @note       This function is used for debug purpose.
  *
  */
void I3C_PresentStateInfo(I3C_DEVICE_T *dev)
{
    volatile uint32_t sts;
    volatile uint32_t reg_val[2];

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return;
    }

    reg_val[0] = dev->port->PRESENTS;
    reg_val[1] = dev->port->CCCDEVS;
    I3C_DrvMsg("[ DRV ] Present state info: 0x%08x\n", reg_val[0]);

    sts = ((reg_val[0] & I3CS_PRESENTS_TFRTYPE_Msk) >> I3CS_PRESENTS_TFRTYPE_Pos);
    if (sts == 0UL)
    {
        I3C_DrvMsg("\tDevice in IDLE state\n");
    }
    else
    {
        if (sts == 1UL)
        {
            I3C_DrvMsg("\tHot-Join Transfer State\n");
        }
        else if (sts == 2UL)
        {
            I3C_DrvMsg("\nIBI Transfer State\n");
        }
        else if (sts == 3UL)
        {
            I3C_DrvMsg("\nController Write Transfer Ongoing\n");
        }
        else if (sts == 5UL)
        {
            I3C_DrvMsg("\nController Read Transfer Ongoing\n");
        }
        else if (sts == 6UL)
        {
            I3C_DrvMsg("\nTarget in Halt State, waiting for resume\n");
        }
        else
        {
            I3C_DrvMsg("\nTarget error code: 0x%x\n", sts);
        }
    }

    I3C_DrvMsg("\n");
}

/**
  * @brief      Reset and Resume Target
  *
  * @param[in]  dev         The pointer of the specified I3C device
  * @param[in]  ExtCmdIdx   The index of the extended command to reset
  *
  * @retval     None
  *
  * @details    This function is used to reset and resume the Target.
  *
  */
static void I3C_TgtResetAndResume(I3C_DEVICE_T *dev, uint8_t ExtCmdIdx)
{
    uint32_t u32Timeout;

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return;
    }

    /* Reset all FIFO -> apply resume */
    dev->port->RSTCTL = (I3CS_RSTCTL_RESPRST_Msk | I3CS_RSTCTL_RXRST_Msk);

    u32Timeout = (SystemCoreClock / 1000UL);
    if (u32Timeout == 0UL)
    {
        u32Timeout = 0x1000UL;
    }
    while ((dev->port->RSTCTL != 0UL) && (u32Timeout != 0UL))
    {
        u32Timeout--;
    }
    if (u32Timeout == 0UL)
    {
        I3C_DrvMsg("[ DRV ] ERROR. I3C_TgtResetAndResume timeout on RSTCTL.\n");
        return;
    }

    /* Reset Extended Command Transmit Data Buffer */
    if (ExtCmdIdx == 0xFFU)
    {
        dev->port->EXTDBRST = 0xFF;
    }
    else
    {
        dev->port->EXTDBRST = (1UL << ExtCmdIdx);
    }

    u32Timeout = (SystemCoreClock / 1000UL);
    if (u32Timeout == 0UL)
    {
        u32Timeout = 0x1000UL;
    }
    while ((dev->port->EXTDBRST != 0UL) && (u32Timeout != 0UL))
    {
        u32Timeout--;
    }
    if (u32Timeout == 0UL)
    {
        I3C_DrvMsg("[ DRV ] ERROR. I3C_TgtResetAndResume timeout on EXTDBRST.\n");
        return;
    }

    dev->port->DEVCTL |= I3CS_DEVCTL_RESUME_Msk;

    u32Timeout = (SystemCoreClock / 1000UL);
    if (u32Timeout == 0UL)
    {
        u32Timeout = 0x1000UL;
    }
    while (((dev->port->DEVCTL & I3CS_DEVCTL_RESUME_Msk) != 0UL) && (u32Timeout != 0UL))
    {
        u32Timeout--;
    }
    if (u32Timeout == 0UL)
    {
        I3C_DrvMsg("[ DRV ] ERROR. I3C_TgtResetAndResume timeout on RESUME.\n");
        return;
    }

    I3C_DrvMsg("[ DRV ] Target Reset and Resume Completed.\n");
}

/**
  * @brief      Pop words from the RX FIFO into the RX buffer
  *
  * @param[in]  dev         The pointer of the specified I3C device
  * @param[in]  pu32RxBuf   The pointer of the RX buffer
  * @param[in]  u32Capacity The capacity of the RX buffer in words
  * @param[in,out] pu32Idx  The current word index of the RX buffer
  * @param[in]  u32Words    The word count to pop from the RX FIFO
  *
  * @retval     I3C_STS_NO_ERR          All words are stored
  * @retval     I3C_STS_RX_OVERFLOW     Some words are dropped due to the RX buffer is full
  *
  * @details    The RX FIFO is always drained to keep it in sync with the Response Queue.
  *
  */
static int32_t I3C_TgtPopRxWords(I3C_DEVICE_T *dev, uint32_t *pu32RxBuf, uint32_t u32Capacity,
                                 volatile uint32_t *pu32Idx, uint32_t u32Words)
{
    uint32_t u32Data;
    uint32_t i;
    int32_t  i32Ret = I3C_STS_NO_ERR;

    for (i = 0UL; i < u32Words; i++)
    {
        u32Data = dev->port->TXRXDAT;

        if (*pu32Idx < u32Capacity)
        {
            pu32RxBuf[*pu32Idx] = u32Data;
            (*pu32Idx)++;
        }
        else
        {
            i32Ret = I3C_STS_RX_OVERFLOW;
        }
    }

    return i32Ret;
}

/**
  * @brief      Get Target Response Result in Controller Write Operation
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     I3C_STS_NO_ERR          No error
  * @retval     I3C_STS_INVALID_INPUT   Invalid input parameter
  * @retval     I3C_STS_RX_OVERFLOW     Received data exceeds dev->rx_buf_size. The exceeding data is dropped
  *                                     and tgtRespQ[0].RxBufLen only counts the data stored in rx_buf
  *
  * @details    This function is used to get Target Response Result in Controller Write Operation.
  *             dev->rx_len is updated with the bytes occupied in rx_buf, including the CMD word and word padding.
  * @note       This function is used for Target to get Response Result.
  *
  */
int32_t I3C_TgtRecv(I3C_DEVICE_T *dev)
{
    uint8_t             u8DataLen;
    uint8_t             u8TargetID;
    uint8_t             u8CmdSize;
    uint8_t             u8ErrSts;
    volatile uint32_t   RxBufIdx;
    volatile uint32_t   u32RespQ;
    uint32_t            *pu32RxBuf;
    uint32_t            u32RxCapacity;
    uint32_t            u32MaxLen;
    volatile uint32_t   RxTimeout;
    int32_t             i32RxSts;

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL) || (dev->rx_buf == NULL) || (dev->rx_buf_size < 4UL))
    {
        return I3C_STS_INVALID_INPUT;
    }

    if (!(dev->port->INTSTS & I3CS_INTSTS_RESPRDY_Msk))
    {
        return I3C_STS_RESPQ_EMPTY;
    }

    dev->tgtRespQ[0].ErrSts = (uint8_t)I3C_TGTRESP_INITIAL_VALUE;

    dev->tgtRespQ[0].RxBufAddr = 0;
    dev->tgtRespQ[0].RxBufLen  = 0;
    dev->rx_len                = 0;

    /* Step 1. Get and parse the first RespQ */
    u32RespQ = dev->port->RESPQUE;

    if (!(u32RespQ & I3C_TGTRESP_FIRST_Msk))
    {
        return I3C_STS_RESPQ_NOT_FIRST;
    }

    u8DataLen  = (uint8_t)((u32RespQ & I3C_TGTRESP_DATLEN_Msk) >> I3C_TGTRESP_DATLEN_Pos);
    u8TargetID = (uint8_t)((u32RespQ & I3C_TGTRESP_TID_Msk) >> I3C_TGTRESP_TID_Pos);
    u8CmdSize  = (uint8_t)((u32RespQ & I3C_TGTRESP_CMDSIZE_Msk) >> I3C_TGTRESP_CMDSIZE_Pos);
    u8ErrSts   = (uint8_t)((u32RespQ & I3C_TGTRESP_ERRSTS_Msk) >> I3C_TGTRESP_ERRSTS_Pos);

    if ((int32_t)u8ErrSts != I3C_STS_NO_ERR)
    {
        return (u32RespQ & I3C_TGTRESP_ERRSTS_Msk);
    }

    dev->tgtRespQ[0].IsDEFTGTS  = ((u32RespQ & I3C_TGTRESP_DEFTGTS_Msk) == 0UL) ? 0U : 1U;
    dev->tgtRespQ[0].IsCCCWrite = ((u32RespQ & I3C_TGTRESP_CCCWR_Msk) == 0UL) ? 0U : 1U;
    dev->tgtRespQ[0].TargetID = u8TargetID;
    dev->tgtRespQ[0].ErrSts   = u8ErrSts;
    dev->tgtRespQ[0].CmdSize  = u8CmdSize;
    dev->tgtRespQ[0].CmdWord  = 0;
    dev->tgtRespQ[0].CmdCCC   = 0;

    RxBufIdx  = 0;
    i32RxSts  = I3C_STS_NO_ERR;
    pu32RxBuf = (uint32_t *)((uint32_t)dev->rx_buf);
    u32RxCapacity = dev->rx_buf_size / 4UL;
    u32MaxLen = dev->rx_buf_size - ((u8CmdSize != 0U) ? 4UL : 0UL); // Max data bytes of the transfer

    /*
        u8CmdSize 0x0: First RX is the first Data Word of the Transfer.
        u8CmdSize 0x1: Command Word in the First RX FIFO. Only byte-0 is valid for the HDR CMD code or the CCC code.
        u8CmdSize 0x2: Command Word in the First RX FIFO. Only byte-0 for the HDR CMD code or the CCC code and byte-1 for CCC Defining Byte.
    */
    if (u8CmdSize != 0U)
    {
        (void)I3C_TgtPopRxWords(dev, pu32RxBuf, u32RxCapacity, &RxBufIdx, 1UL);
        I3C_DrvMsg("[ DRV ] CCC/CMD code: 0x%08x\n", pu32RxBuf[0]);
    }

    if (I3C_TgtPopRxWords(dev, pu32RxBuf, u32RxCapacity, &RxBufIdx, (u8DataLen + 3UL) / 4UL) != I3C_STS_NO_ERR)
    {
        i32RxSts = I3C_STS_RX_OVERFLOW;
    }

    dev->rx_len = RxBufIdx * 4UL;

    I3C_DrvMsg("[ DRV ] RESPQ: 0x%08x (TID: %d) (#0)\n", u32RespQ, u8TargetID);

    if (u8CmdSize != 0U)
    {
        if (u8CmdSize == 2U)
        {
            dev->tgtRespQ[0].CmdWord = (pu32RxBuf[0] & 0xFFFFUL);
            dev->tgtRespQ[0].CmdCCC = dev->rx_buf[0];
        }
        else
        {
            // u8CmdSize 1 or Others
            dev->tgtRespQ[0].CmdWord = (pu32RxBuf[0] & 0xFFUL);
            dev->tgtRespQ[0].CmdCCC = dev->rx_buf[0];
        }

        dev->tgtRespQ[0].RxBufAddr = (uint32_t)(&pu32RxBuf[1]); // the First Data entry in the RX FIFO for the transfer's encoded command word
    }
    else
    {
        dev->tgtRespQ[0].RxBufAddr = (uint32_t)(&pu32RxBuf[0]);
    }

    dev->tgtRespQ[0].RxBufLen = (u8DataLen > u32MaxLen) ? u32MaxLen : u8DataLen;

    if ((u32RespQ & I3C_TGTRESP_LAST_Msk))
    {
        return i32RxSts;
    }

    /* Step 2. Parse the remains RespQ(s) */
    RxTimeout = (SystemCoreClock / 5UL);
    while (RxTimeout != 0UL)
    {
        RxTimeout--;

        if ((dev->port->INTSTS & I3CS_INTSTS_RESPRDY_Msk) == 0UL)
        {
            continue;
        }

        u32RespQ = dev->port->RESPQUE;

        u8DataLen  = (uint8_t)((u32RespQ & I3C_TGTRESP_DATLEN_Msk) >> I3C_TGTRESP_DATLEN_Pos);
        u8TargetID = (uint8_t)((u32RespQ & I3C_TGTRESP_TID_Msk) >> I3C_TGTRESP_TID_Pos);
        u8ErrSts   = (uint8_t)((u32RespQ & I3C_TGTRESP_ERRSTS_Msk) >> I3C_TGTRESP_ERRSTS_Pos);

        if ((int32_t)u8ErrSts != I3C_STS_NO_ERR)
        {
            return (u32RespQ & I3C_TGTRESP_ERRSTS_Msk);
        }

        if (I3C_TgtPopRxWords(dev, pu32RxBuf, u32RxCapacity, &RxBufIdx, (u8DataLen + 3UL) / 4UL) != I3C_STS_NO_ERR)
        {
            i32RxSts = I3C_STS_RX_OVERFLOW;
        }
        dev->rx_len = RxBufIdx * 4UL;
        I3C_DrvMsg("[ DRV ] RESPQ: 0x%08x (TID: %d) (#1)\n", u32RespQ, u8TargetID);

        dev->tgtRespQ[0].RxBufLen += u8DataLen;

        if (dev->tgtRespQ[0].RxBufLen > u32MaxLen)
        {
            dev->tgtRespQ[0].RxBufLen = u32MaxLen;
        }

        if ((u32RespQ & I3C_TGTRESP_LAST_Msk))
        {
            return i32RxSts;
        }
    }

    if (RxTimeout == 0UL)
    {
        I3C_DrvMsg("\n\tI3C_TgtRecv timeout\n\n");
        return I3C_TIMEOUT_ERR;
    }

    return I3C_STS_NO_ERR;
}

/**
  * @brief      Prepare Target Extended Transmit Command Data for Controller Read Operation
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     I3C_STS_NO_ERR          No error
  * @retval     I3C_STS_INVALID_INPUT   Invalid input parameter, or dev->tx_len exceeds dev->tx_buf_size
  *
  * @details    This function is used to prepare Target Extended Transmit Command Data for Controller Read Operation.
  *
  */
int32_t I3C_TgtSend(I3C_DEVICE_T *dev)
{
    volatile uint32_t i;
    uint32_t u32Timeout;
    uint8_t target_idx;
    uint8_t cmd_idx;
    uint8_t ccc_code;
    uint8_t def_byte;
    uint32_t txlen;
    const uint32_t *p32Buf;

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL) || (dev->tx_buf == NULL))
    {
        return I3C_STS_INVALID_INPUT;
    }

    target_idx = dev->target_index;
    cmd_idx    = dev->target_extcmd;
    ccc_code   = dev->ccc_code;
    def_byte   = (dev->is_DB != 0U) ? dev->DB : 0x0U;
    txlen      = dev->tx_len;

    if ((cmd_idx >= I3C_DEVICE_EXTCMD_CNT) || (((txlen + 3UL) & ~3UL) > dev->tx_buf_size))
    {
        return I3C_STS_INVALID_INPUT;
    }

    I3C_DrvMsg("[ DRV ] I3C_TgtSend. CCC 0x%x.\n", dev->ccc_code);

    /* Reset EXT CMD Transmit Data Buffer first */
    dev->port->EXTDBRST = ((1UL << cmd_idx));

    u32Timeout = (SystemCoreClock / 1000UL);
    if (u32Timeout == 0UL)
    {
        u32Timeout = 0x1000UL;
    }
    while ((dev->port->EXTDBRST != 0UL) && (u32Timeout != 0UL))
    {
        u32Timeout--;
    }
    if (u32Timeout == 0UL)
    {
        I3C_DrvMsg("[ DRV ] ERROR. I3C_TgtSend timeout on EXTDBRST.\n");
        return I3C_TIMEOUT_ERR;
    }

    /* Push data to EXT CMD TX Buffer */
    p32Buf = (const uint32_t *)((uint32_t)dev->tx_buf);

    for (i = 0UL; i < ((txlen + 3UL) / 4UL); i++)
    {
        dev->port->EXTDAT[cmd_idx] = p32Buf[i];
    }

    if (ccc_code == 0U)
    {
        /* For SDR read transfer */

        dev->port->EXTCMD[cmd_idx].WORD2 = (txlen << I3C_TGTCMDW2_DATALEN_Pos);

        dev->port->EXTCMD[cmd_idx].WORD1 =
            (((target_idx & 0xFUL) << I3C_TGTCMDW1_ADDRIDX_Pos) |
             I3C_TGTCMDW1_CMDVLD_Msk |
             I3C_TGTCMDW1_FINITEDL_Msk |
             I3C_TGTCMDW1_CMDEN);
    }
    else
    {
        /* For CCC, HDR-DDR and BT read transfer */

        if (dev->is_HDRBT_cmd != 0U)
        {
            I3C_DrvMsg("[ DRV ] EXTCMD WORD2 - 0x%08x.\n", dev->HDRBT_cmd);
            dev->port->EXTCMD[cmd_idx].WORD2 = dev->HDRBT_cmd;
        }
        else
        {
            if (dev->is_HDR_cmd != 0U)
            {
                ccc_code = dev->HDR_cmd;
            }

            dev->port->EXTCMD[cmd_idx].WORD2 =
                ((txlen << I3C_TGTCMDW2_DATALEN_Pos) |
                 ((def_byte & 0xFFUL) << I3C_TGTCMDW2_DEFBYTE_Pos) |
                 (ccc_code << I3C_TGTCMDW2_CCCHEAD_Pos));
        }

        I3C_DrvMsg("[ DRV ] EXTCMD WORD1 - 0x%08x.\n", (uint32_t)(((target_idx & 0xFUL) << I3C_TGTCMDW1_ADDRIDX_Pos) |
                                                                  ((dev->is_HDR_cmd != 0U) ? 0x0UL : ((dev->is_HDRBT_cmd != 0U) ? 0x0UL : I3C_TGTCMDW1_CCC_Msk)) |
                                                                  I3C_TGTCMDW1_CMDVLD_Msk |
                                                                  ((dev->is_HDRBT_cmd != 0U) ? I3C_TGTCMDW1_BTDLEN_Msk : 0x0UL) |
                                                                  I3C_TGTCMDW1_FINITEDL_Msk |
                                                                  I3C_TGTCMDW1_CMDEN));
        dev->port->EXTCMD[cmd_idx].WORD1 =
            (((target_idx & 0xFUL) << I3C_TGTCMDW1_ADDRIDX_Pos) |
             ((dev->is_HDR_cmd != 0U) ? 0x0UL : ((dev->is_HDRBT_cmd != 0U) ? 0x0UL : I3C_TGTCMDW1_CCC_Msk)) |
             I3C_TGTCMDW1_CMDVLD_Msk |
             ((dev->is_HDRBT_cmd != 0U) ? I3C_TGTCMDW1_BTDLEN_Msk : 0x0UL) |
             I3C_TGTCMDW1_FINITEDL_Msk |
             I3C_TGTCMDW1_CMDEN);
    }

    /*
        User need to parse Extended Command Status in EXTCMD.WORD1[15:8] while EXTFINS set to 1 (EXTCMD Has Finished Status).
        Refer to I3C_TgtGetSendResult(...) API.
    */

    dev->ccc_code     = 0x0;
    dev->is_DB        = FALSE;
    dev->is_HDR_cmd   = FALSE;
    dev->is_HDRBT_cmd = FALSE;

    return I3C_STS_NO_ERR;
}

/**
  * @brief      Get Target Extended Transmit Command Result in Controller Read Operation
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     I3C_STS_NO_ERR          No error
  * @retval     I3C_STS_INVALID_INPUT   Invalid input parameter
  * @retval     I3C_STS_INVALID_STATE   Invalid state
  *
  * @details    This function is used to get Target Extended Transmit Command Result in Controller Read Operation.
  * @note       This function is used for Target to get Extended Transmit Command Result.
  *
  */
int32_t I3C_TgtGetSendResult(I3C_DEVICE_T *dev)
{
    volatile uint32_t i;
    volatile uint32_t u32CMDDoneBitMsk;
    uint32_t CmdRegVal[2];

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return I3C_STS_INVALID_INPUT;
    }

    if (!(dev->port->INTSTS & I3CS_INTSTS_EXTFINS_Msk))
    {
        return I3C_STS_INVALID_STATE;
    }

    u32CMDDoneBitMsk = dev->port->EXTCMDFS;
    dev->extcmdsts = u32CMDDoneBitMsk;

    /* Extended Transmit Command 0 ~ 3*/
    for (i = 0UL; i < I3C_DEVICE_EXTCMD_CNT; i++)
    {
        if (u32CMDDoneBitMsk & (1UL << i))
        {
            uint32_t err_sts;
            uint32_t dat_len;

            CmdRegVal[0] = dev->port->EXTCMD[i].WORD1;
            CmdRegVal[1] = dev->port->EXTCMD[i].WORD2;

            I3C_DrvMsg("[ DRV ] EXT CMD %d Reg:\n", i);
            I3C_DrvMsg("\tReg 0: 0x%08x\n", CmdRegVal[0]);
            I3C_DrvMsg("\tReg 1: 0x%08x\n", CmdRegVal[1]);
            I3C_DrvMsg("\t====================\n");

            err_sts = (CmdRegVal[0] & I3C_TGTCMDW1_ERRSTS_Msk);
            dat_len = ((CmdRegVal[1] & I3C_TGTCMDW2_DATALEN_Msk) >> I3C_TGTCMDW2_DATALEN_Pos);

            if (err_sts == I3C_TGTCMDSTS_NO_ERR)
            {
                I3C_DrvMsg("\t[ EXTCMD no ERROR ]\n");
                I3C_DrvMsg("\t[ %s Read ]\n", ((CmdRegVal[0] & I3C_TGTCMDW1_CCC_Msk) == 0UL) ? "Private" : "CCC Direct");

                if (CmdRegVal[0] & I3C_TGTCMDW1_FINITEDL_Msk)   //Finite length transfer
                {
                    I3C_DrvMsg("\t[ Remains %d-bytes ]\n", dat_len);
                }
                else
                {
                    I3C_DrvMsg("\t[ Transfer %d-bytes ]\n", dat_len);
                }
            }
            else
            {
                uint32_t dev_sts;

                I3C_DrvMsg("\t[ EXTCMD ERROR Status : 0x%08x ] (CMD W1: 0x%08x)\n", err_sts, CmdRegVal[0]);

                switch (err_sts)
                {
                    case I3C_TGTCMDSTS_CRC_ERR:
                        I3C_DrvMsg("\t# CRC Error \n");
                        break;

                    case I3C_TGTCMDSTS_PARITY_ERR:
                        I3C_DrvMsg("\t# Parity Error \n");
                        break;

                    case I3C_TGTCMDSTS_FRAME_ERR:
                        I3C_DrvMsg("\t# Frame Error \n");
                        break;

                    case I3C_TGTCMDSTS_FLOW_ERR:
                        I3C_DrvMsg("\t# Underflow/Overflow Error \n");
                        break;

                    case I3C_TGTCMDSTS_SDA_STUCK_ERR:
                        I3C_DrvMsg("\t# SDA Stuck Error \n");
                        break;

                    case I3C_TGTCMDSTS_CONTROLLER_TERMINATE_ERR:
                        I3C_DrvMsg("\t# Controller early terminal Error \n");
                        break;

                    case I3C_TGTCMDSTS_PEC_ERR:
                        I3C_DrvMsg("\t# PEC Error \n");
                        break;

                    default:
                        I3C_DrvMsg("# Undefined status \n");
                        break;
                }

                dev_sts = dev->port->CCCDEVS;
                I3C_DrvMsg("\t[  Device Operating Status : 0x%08x ]\n", dev_sts);

                if (dev_sts != 0UL)
                {
                    if (dev_sts & I3CS_CCCDEVS_PROTERR_Msk)
                    {
                        I3C_DrvMsg("\t# Protocol Error \n");
                    }

                    if (dev_sts & I3CS_CCCDEVS_UDFERR_Msk)
                    {
                        I3C_DrvMsg("\t# Underflow Error \n");
                    }

                    if (dev_sts & I3CS_CCCDEVS_OVFERR_Msk)
                    {
                        I3C_DrvMsg("\t# Overflow Error \n");
                    }

                    if (dev_sts & I3CS_CCCDEVS_DATNRDY_Msk)
                    {
                        I3C_DrvMsg("\t# Data Not Ready \n");
                    }

                    if (dev_sts & I3CS_CCCDEVS_BFNAVAIL_Msk)
                    {
                        I3C_DrvMsg("\t# Buffer Not Available \n");
                    }

                    if (dev_sts & I3CS_CCCDEVS_FRAMEERR_Msk)
                    {
                        I3C_DrvMsg("\t# Frame Error \n");
                    }

                    if (dev_sts & I3CS_CCCDEVS_SLVBUSY_Msk)
                    {
                        I3C_DrvMsg("\t# Target Busy \n");
                        I3C_TgtResetAndResume(dev, i);
                    }
                }

                I3C_DrvMsg("\n");
            }
        }
    }

    I3C_DrvMsg("\n");

	return I3C_STS_NO_ERR;
}

/**
  * @brief      Issue In-Band Interrupt Event in Target
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     I3C_STS_NO_ERR          No error
  * @retval     I3C_STS_INVALID_INPUT   Invalid input parameter
  *
  * @details    This function is used to issue In-Band Interrupt Event in Target.
  *
  */
int32_t I3C_TgtIssueIBI(I3C_DEVICE_T *dev)
{
    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return I3C_STS_INVALID_INPUT;
    }

    if ((dev->port->SLVEVNTS & I3CS_SLVEVNTS_SIREN_Msk) == 0UL)
    {
        I3C_DrvMsg("[ DRV ] ERROR. Target Interrupt Request NOT Enabled. \n\n");
        return I3C_STS_INVALID_INPUT;
    }

    if ((dev->port->SIR & I3CS_SIR_EN_Msk) != 0UL)
    {
        I3C_DrvMsg("[ DRV ] ERROR. SIR pending, 0x%x. \n\n", dev->port->SIR);
        return I3C_STS_INVALID_INPUT;
    }

    if (dev->target_index >= (I3C_MAIN_TGT_CNT + I3C_VIRTUAL_TGT_CNT))
    {
        I3C_DrvMsg("[ DRV ] ERROR. Invalid Target index, 0x%x. \n\n", dev->target_index);
        return I3C_STS_INVALID_INPUT;
    }

    switch (dev->ibi_type)
    {
        case I3C_IBI_TYPE_TS:
            /* Timestamp Counter Auto Mode Enable */
            dev->port->DEVCTL |= (I3CS_DEVCTL_TSCAUTO_Msk);
            break;

        case I3C_IBI_TYPE_TIR:
            break;

        default:
            return I3C_STS_INVALID_INPUT;
            break;
    }

    /* Check if payload length > 4-bytes */
    if (dev->ibi_len > 4U)
    {
        return I3C_STS_INVALID_INPUT;
    }

    /* Program IBI payload data, payload length and MDB */
    dev->port->SIR    = (((dev->ibi_len & 0xFFUL) << I3CS_SIR_DATLEN_Pos) | ((dev->ibi_MDB & 0xFFUL) << I3CS_SIR_MDB_Pos) | (0U << I3CS_SIR_CTL_Pos));
    dev->port->SIRDAT = dev->ibi_payload;

    /* Trigger IBI request */
    /* SIR EN bit be cleared automatically after the Controller accepts the IBI request or Target unable to issue the IBI request */
    if (dev->ibi_type == I3C_IBI_TYPE_TS)
    {
        dev->port->SIR |= ((dev->target_index << I3CS_SIR_TGTIDX_Pos) | I3CS_SIR_EN_Msk | I3CS_SIR_TS_Msk);
    }
    else
    {
        dev->port->SIR |= ((dev->target_index << I3CS_SIR_TGTIDX_Pos) | I3CS_SIR_EN_Msk);
    }


	return I3C_STS_NO_ERR;
}

/**
  * @brief      Parse Error Condition and Recovery in Target
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     None
  *
  * @details    This function is used to parse Error Condition and Recovery in Target.
  *
  */
void I3C_TgtHandleTransErr(I3C_DEVICE_T *dev)
{
    uint32_t dev_status;
    uint32_t err_status;

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return;
    }

    dev_status = dev->port->CCCDEVS;

    I3C_DrvMsg("[ DRV ] Target device status 0x%08x.\n", dev_status);
    if (dev_status)
    {
        uint32_t resume = FALSE;

        if (dev_status & I3CS_CCCDEVS_SLVBUSY_Msk)
        {
            I3C_DrvMsg("\t#Target busy status\n");
            resume = TRUE;
        }

        if (dev_status & I3CS_CCCDEVS_FRAMEERR_Msk)
        {
            I3C_DrvMsg("\t# Dev frame error\n");
        }

        if (dev_status & I3CS_CCCDEVS_BFNAVAIL_Msk)
        {
            I3C_DrvMsg("\t# Dev buffer not available\n");
        }

        if (dev_status & I3CS_CCCDEVS_DATNRDY_Msk)
        {
            I3C_DrvMsg("\t# Dev data not ready\n");
        }

        if (dev_status & I3CS_CCCDEVS_OVFERR_Msk)
        {
            I3C_DrvMsg("\t# Dev overflow error\n");
        }

        if (dev_status & I3CS_CCCDEVS_UDFERR_Msk)
        {
            I3C_DrvMsg("\t# Dev underflow error\n");
        }

        if (dev_status & I3CS_CCCDEVS_PROTERR_Msk)
        {
            I3C_DrvMsg("\t# Dev protocol error\n");
        }

        I3C_DrvMsg("\t# Activity Mode:[0x%x] / Pending Interrupt:[0x%x]",
                   (uint32_t)((dev_status & I3CS_CCCDEVS_ACTMODE_Msk) >> I3CS_CCCDEVS_ACTMODE_Pos),
                   (uint32_t)((dev_status & I3CS_CCCDEVS_PENDINT_Msk) >> I3CS_CCCDEVS_PENDINT_Pos));

        /* Resume Target if necessary */
        if (resume)
        {
            I3C_DrvMsg("\tResuming the Target\n\n");

            dev->port->DEVCTL |= I3CS_DEVCTL_RESUME_Msk;
        }
    }

    err_status = dev->tgtRespQ[0].ErrSts;
    I3C_DrvMsg("[ DRV ] Target response error status 0x%08x.\n", err_status);

    switch (err_status)
    {
        case I3C_TGTRESP_CRC_ERR:
            I3C_DrvMsg("\t# Transfer Error: CRC Error (Controller write in DDR mode) \n");
            break;

        case I3C_TGTRESP_PARITY_ERR:
            I3C_DrvMsg("\t# Transfer Error: Parity Error (Controller write in both DDR and SDR mode) \n");
            break;

        case I3C_TGTRESP_FRAME_ERR:
            I3C_DrvMsg("\t# Transfer Error: Frame Error (Controller write in HDR mode) \n");
            break;

        case I3C_TGTRESP_FLOW_ERR:
            I3C_DrvMsg("\t# Transfer Error: Underflow/Overflow Error \n");
            break;

        case I3C_TGTRESP_SDA_STUCK_ERR:
            I3C_DrvMsg("\t# Transfer Error: SDA Stuck Error \n");
            break;

        case I3C_TGTRESP_CONTROLLER_TERMINATE_ERR:
            I3C_DrvMsg("\t# Transfer Error: Controller early terminal Error \n");
            break;

        case I3C_TGTRESP_PEC_ERR:
            I3C_DrvMsg("\t# Transfer Error: PEC Error \n");
            break;

        default:
            I3C_DrvMsg("\t# Unknown Error \n");
            break;
    }

    I3C_DrvMsg("\n");
}

/**
  * @brief      Handle Target Interrupt Status
  *
  * @param[in]  dev     The pointer of the specified I3C device
  *
  * @retval     None
  *
  * @details    This function is used to handle Target Interrupt Status.
  *
  */
void I3C_TgtHandleIntSts(I3C_DEVICE_T *dev)
{
    volatile uint32_t i;
    volatile uint32_t idx;

    I3C_DrvMsg("\n");

    /* cppcheck-suppress misra-c2012-11.9 */
    if ((dev == NULL) || (dev->port == NULL))
    {
        return;
    }

    if (dev->intsts & I3C_INTSTS_DA_ASSIGNED)
    {
        /* Main Target Address */
        if (dev->port->DEVADDR & I3CS_DEVADDR_DAVALID_Msk)
        {
            I3C_DrvMsg("[ DRV ] Set to I3C mode, DA: 0x%02x.\n", (uint8_t)((dev->port->DEVADDR & I3CS_DEVADDR_DA_Msk) >> I3CS_DEVADDR_DA_Pos));
            dev->target_da[0] = (uint8_t)((dev->port->DEVADDR & I3CS_DEVADDR_DA_Msk) >> I3CS_DEVADDR_DA_Pos);
        }
        else
        {
            I3C_DrvMsg("[ DRV ] Set to I2C mode, SA: 0x%02x.\n", (uint8_t)((dev->port->DEVADDR & I3CS_DEVADDR_SA_Msk) >> I3CS_DEVADDR_SA_Pos));
            dev->target_da[0] = 0x0;
            dev->target_sa[0] = (uint8_t)((dev->port->DEVADDR & I3CS_DEVADDR_SA_Msk) >> I3CS_DEVADDR_SA_Pos);
        }

        /* Virtual Target 1~2 Address */
        for (i = 0UL; i < I3C_VIRTUAL_TGT_CNT; i++)
        {
            idx = i + I3C_MAIN_TGT_CNT; /* idx start from I3C_MAIN_TGT_CNT */

            if (dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_DAVALID_Msk)
            {
                I3C_DrvMsg("[ DRV ] Set to I3C mode, DA: 0x%02x. (VT%d)\n", (uint8_t)((dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_DADDR_Msk) >> I3CS_VTGTADDR_DADDR_Pos), idx);
                dev->target_da[idx] = (uint8_t)((dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_DADDR_Msk) >> I3CS_VTGTADDR_DADDR_Pos);
            }
            else
            {
                I3C_DrvMsg("[ DRV ] Set to I2C mode, SA: 0x%02x. (VT%d)\n", (uint8_t)((dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_SADDR_Msk) >> I3CS_VTGTADDR_SADDR_Pos), idx);
                dev->target_da[idx] = 0;
                dev->target_sa[idx] = (uint8_t)((dev->port->VTGTCFG[i].ADDR & I3CS_VTGTADDR_SADDR_Msk) >> I3CS_VTGTADDR_SADDR_Pos);
            }
        }
    }

    if (dev->intsts & I3C_INTSTS_GRPDA_ASSIGNED)
    {
        /* Group Address 0~3 */
        for (i = 0UL; i < I3C_GROUP_TGT_CNT; i++)
        {
            idx = i + I3C_MAIN_TGT_CNT + I3C_VIRTUAL_TGT_CNT; /* idx start from I3C_MAIN_TGT_CNT + I3C_VIRTUAL_TGT_CNT */

            if ((dev->port->GRPASTS[i] & (0x1FUL << I3CS_GRPASTS_GRPAVLD0_Pos)) != 0UL)
            {
                dev->target_da[idx] = (uint8_t)(dev->port->GRPASTS[i] & I3CS_GRPASTS_GRPADDR_Msk);
                I3C_DrvMsg("[ DRV ] Group-%d Addr 0x%02x ... Enabled to 0x%x.\n", i, dev->target_da[idx], (dev->port->GRPASTS[i] >> I3CS_GRPASTS_GRPAVLD0_Pos));
            }
            else
            {
                dev->target_da[idx] = 0;
                I3C_DrvMsg("[ DRV ] Group-%d Addr 0x%02x ... Disabled.\n", i, dev->target_da[idx]);
            }
        }
    }

    if (dev->intsts & I3C_INTSTS_CCC_UPDATED)
    {
        if (dev->port->SLVEVNTS & I3CS_SLVEVNTS_MWLUPD_Msk)
        {
            dev->port->SLVEVNTS = I3CS_SLVEVNTS_MWLUPD_Msk;
            I3C_DrvMsg("[ DRV ] Updated MWL to 0x%x.\n", (uint32_t)((dev->port->SLVMXLEN & I3CS_SLVMXLEN_MWL_Msk) >> I3CS_SLVMXLEN_MWL_Pos));
        }
        else if (dev->port->SLVEVNTS & I3CS_SLVEVNTS_MRLUPD_Msk)
        {
            dev->port->SLVEVNTS = I3CS_SLVEVNTS_MRLUPD_Msk;
            I3C_DrvMsg("[ DRV ] Updated MRL to 0x%x. IBI len %d.\n",
                       (uint32_t)((dev->port->SLVMXLEN & I3CS_SLVMXLEN_MRL_Msk) >> I3CS_SLVMXLEN_MRL_Pos),
                       (uint32_t)((dev->port->DEVCTL & I3CS_DEVCTL_IBIPSIZE_Msk) >> I3CS_DEVCTL_IBIPSIZE_Pos));

            I3C_TgtResetAndResume(dev, 0xFF);
        }
        else
        {
            I3C_DrvMsg("[ DRV ] Updated - ENTAS%d.\n", (uint32_t)((dev->port->SLVEVNTS & I3CS_SLVEVNTS_ACTSTSTS_Msk) >> I3CS_SLVEVNTS_ACTSTSTS_Pos));
            I3C_DrvMsg("[ DRV ] Updated - HJEN %d.\n", (uint32_t)((dev->port->SLVEVNTS & I3CS_SLVEVNTS_HJEN_Msk) >> I3CS_SLVEVNTS_HJEN_Pos));
            I3C_DrvMsg("[ DRV ] Updated - SIREN %d.\n", (uint32_t)((dev->port->SLVEVNTS & I3CS_SLVEVNTS_SIREN_Msk) >> I3CS_SLVEVNTS_SIREN_Pos));
        }
    }

    I3C_DrvMsg("\n");
}

/** @} end of group I3C_EXPORTED_FUNCTIONS */
/** @} end of group I3C_Driver */
/** @} end of group Standard_Driver */
