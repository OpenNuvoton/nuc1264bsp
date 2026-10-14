/**************************************************************************//**
 * @file     i3cs.c
 * @version  V3.00
 * @brief    NUC1264 series I3CS Controller (I3CS) driver source file.
 *           This source file is for compatibility with the usage of NUC1263 sample code.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2022 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include "NuMicro.h"


/** @cond HIDDEN_SYMBOLS */
#ifndef I3CS_DrvMsg
#define UNUSED_I3CS(x)   (void)(x)
static void _I3CS_DrvMsg(const char *format, ...);

/* Empty Function */
static void _I3CS_DrvMsg(const char *format, ...)
{
    UNUSED_I3CS(format);
}

#define I3CS_DrvMsg _I3CS_DrvMsg
#endif
/** @endcond HIDDEN_SYMBOLS */


/** @addtogroup Standard_Driver Standard Driver
  @{
*/

/** @addtogroup I3CS_Driver I3CS Driver
  @{
*/

/** @addtogroup I3CS_EXPORTED_FUNCTIONS I3CS Exported Functions
  @{
*/

/**
  * @brief      Open I3CS with Static Address and Select Dynamic Address Assignment Mode
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u8StaticAddr    7-bit slave address for I2C operation.
  * @param[in]  u32ModeSel      Initial mode selection to support ENTDAA CCC or Hot-Join generation. Valid values are:
  *                                 - \ref I3CS_SUPPORT_ENTDAA
  *                                 - \ref I3CS_SUPPORT_ADAPTIVE_HJ
  *                                 - \ref I3CS_SUPPORT_IMMEDIATE_HJ
  *
  * @return     None
  *
  * @details    This API is used to configure I3C Target can receive ENTDAA CCC or generate a Hot-Join request.
  *             The 7-bit slave address is used for related I2C operations until I3C Target has a valid Dynamic Address.
  * @note       This API also enables all interrupt status and configures RX FIFO and Response Queue threshold to 0.
  */
void I3CS_Open(I3CS_T *i3cs, uint8_t u8StaticAddr, uint32_t u32ModeSel)
{
    uint8_t u8Sa = (uint8_t)(u8StaticAddr & 0x7FU);

    if (u8Sa == 0U)
    {
        i3cs->DEVADDR &= ~I3CS_DEVADDR_SAVALID_Msk;
    }
    else
    {
        i3cs->DEVADDR &= ~I3CS_DEVADDR_SA_Msk;
        i3cs->DEVADDR |= (I3CS_DEVADDR_SAVALID_Msk | u8Sa);
    }

    /* Enable all interrupt status */
    i3cs->INTSTSEN = 0xFFFFFFFFU;

    /* Set Rx/RespQ threshold to 0 */
    i3cs->DBTHCTL = 0x0;
    i3cs->QUETHCTL = 0x0;

    /* Select the Target ability for enter I3CS mode */
    if (u32ModeSel == I3CS_SUPPORT_ENTDAA)
    {
        /* HJEN disabled: Target supports ENTDAA CCC */
        i3cs->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;
        i3cs->SLVEVNTS &= ~I3CS_SLVEVNTS_HJEN_Msk;
    }
    else if (u32ModeSel == I3CS_SUPPORT_ADAPTIVE_HJ)
    {
        /* Both ADAPTIVE and HJEN enabled: Target generates a Hot-Join request until receive I3CS header 7'h7E on the bus */
        i3cs->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;
        i3cs->SLVEVNTS |= I3CS_SLVEVNTS_HJEN_Msk;
    }
    else if (u32ModeSel == I3CS_SUPPORT_IMMEDIATE_HJ)
    {
        /* Only HJEN enabled: Target generates a Hot-Join request immediately */
        i3cs->DEVCTL &= ~I3CS_DEVCTL_ADAPTIVE_Msk;
        i3cs->SLVEVNTS |= I3CS_SLVEVNTS_HJEN_Msk;
    }
    else
    {
        /* HJEN disabled: Target supports ENTDAA CCC */
        i3cs->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;
        i3cs->SLVEVNTS &= ~I3CS_SLVEVNTS_HJEN_Msk;
    }
}

/**
  * @brief      Reset and Resume I3CS Controller
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u32ResetMask    Software reset operation of I3CS module. Valid values are:
  *                                 - \ref I3CS_RESET_RESP_QUEUE
  *                                 - \ref I3CS_RESET_RX_BUF
  *                                 - \ref I3CS_RESET_ALL_QUEUE_AND_BUF
  * @param[in]  u32EnableResume Enable resume I3C Target. Valid values are TRUE and FALSE.
  *
  * @retval     I3CS_STS_NO_ERR      No error
  * @retval     I3CS_TIMEOUT_ERR     Function time-out
  *
  * @details    This API is used to reset specified FIFO and Queue or resume the I3C Target from the halt state.
  * @note       The application can reset Queues and FIFO only when the Target is disabled or
  *             when the Target is in Halt state(I3CS_CCCDEVS[9] SLVBUSY = 1) after any error occurred from the I3C Controller request.
  */
int32_t I3CS_ResetAndResume(I3CS_T *i3cs, uint32_t u32ResetMask, uint32_t u32EnableResume)
{
    uint8_t u8InHaltState = 0;
    volatile uint32_t u32Timeout;

    if (I3CS_IS_SLAVE_BUSY(i3cs))
    {
        u8InHaltState = 1;
    }

    if (u32ResetMask)
    {
        if (u8InHaltState == 0U)
        {
            /* Disable I3CS controller for reset buffer and queue */
            if (I3CS_Disable(i3cs) != I3CS_STS_NO_ERR)
            {
                return I3CS_TIMEOUT_ERR;
            }
        }

        /* Reset specify source */
        i3cs->RSTCTL = u32ResetMask;
        u32Timeout = (SystemCoreClock / 1000U);
        while ((i3cs->RSTCTL != 0U) && (--u32Timeout)) {}
        if (u32Timeout == 0U)
        {
            return I3CS_TIMEOUT_ERR;
        }

        if (u8InHaltState == 0U)
        {
            /* Enable I3CS controller again */
            if (I3CS_Enable(i3cs) != I3CS_STS_NO_ERR)
            {
                return I3CS_TIMEOUT_ERR;
            }
        }
    }

    /* Reset all Extend CMD buffer */
    i3cs->EXTDBRST = 0xFU;
    u32Timeout = (SystemCoreClock / 1000U);
    while ((i3cs->EXTDBRST != 0UL) && (--u32Timeout)) {}
    if (u32Timeout == 0U)
    {
        return I3CS_TIMEOUT_ERR;
    }

    if ((u32EnableResume != 0U) || (u8InHaltState != 0U))
    {
        /* The application has to take necessary action to handle the error condition and
            then set RESUME bit to resume the controller. */
        /* Target will receive GETSTATUS CCC to clear specify status in I3CS_CCCDEVS register. */
        i3cs->DEVCTL |= I3CS_DEVCTL_RESUME_Msk;
        u32Timeout = (SystemCoreClock / 10U);
        while (((i3cs->DEVCTL&I3CS_DEVCTL_RESUME_Msk) == I3CS_DEVCTL_RESUME_Msk) && (--u32Timeout)) {}
        if (u32Timeout == 0U)
        {
            return I3CS_TIMEOUT_ERR;
        }

        /* RESUME bit is auto-cleared once the controller is ready to accept new transfers. */
    }

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Get Resopnse Status and Receive Data
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[out] pRespQ          The response data structure to get the response data.
  *
  * @retval     I3CS_STS_NO_ERR          No error
  * @retval     I3CS_STS_INVALID_INPUT   Invalid input parameter
  * @retval     I3CS_STS_RESPQ_EMPTY     No Response Queue data
  * @return     Response error status
  *
  * @details    This API is used to get the response data and the received data on Controller write operation.
  */
int32_t I3CS_ParseRespQueue(const I3CS_T *i3cs, uint32_t *pu32RespQ)
{
    uint8_t qn;
    uint8_t u8RespQCnt;

    /* Check if RespQ buffer is empty */
    /* cppcheck-suppress misra-c2012-11.9 */
    if (pu32RespQ == NULL)
    {
        return I3CS_STS_INVALID_INPUT;
    }

    /* Check if RespQ is empty */
    if ((i3cs->QUESTSLV & I3CS_QUESTSLV_RESPLV_Msk) == 0UL)
    {
        return I3CS_STS_RESPQ_EMPTY;
    }

    u8RespQCnt = I3CS_GET_RESPQ_THLD(i3cs) + 1U;

    qn = 0U; // Queue number
    do {
        pu32RespQ[qn] = I3CS_GET_RESP_DATA(i3cs);
        if (!I3CS_IS_RESP_NO_ERR(pu32RespQ[qn]))
        {
            return (pu32RespQ[qn] & I3CS_RESPQUE_ERRSTS_Msk);
        }

        qn++;
        u8RespQCnt--;
    } while (u8RespQCnt != 0U);

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Set Command Queue and Transmit Data for Controller Read
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u8TID           Specified Transmit Transaction ID for Extend Command ID.
  * @param[in]  pu32TxBuf       The buffer to send the data to transmit FIFO.
  * @param[in]  u16WriteBytes   The byte number of TX data.
  *
  * @retval     I3CS_STS_NO_ERR          No error
  * @retval     I3CS_STS_INVALID_INPUT   Invalid input parameter
  * @retval     I3CS_TIMEOUT_ERR         Function time-out
  *
  * @details    This API is used to prepare a Command Queue and TX response data for Controller SDR read operation.
  */
int32_t I3CS_SetCmdQueueAndData(I3CS_T *i3cs, uint8_t u8TID, const uint32_t *pu32TxBuf, uint16_t u16WriteBytes)
{
    uint8_t target_idx = 0U; // Forced used main Target
    volatile uint32_t u32Timeout;

    /* Check if write bytes is exceeded */
    if (u16WriteBytes > (I3CS_DEVICE_EXTTX_BUF_CNT * 4UL))
    {
        return I3CS_STS_INVALID_INPUT;
    }

    /* Valid Extend Command ID is 0, 1, 2 and 3. */
    if (u8TID > 3U)
    {
        return I3CS_STS_INVALID_INPUT;
    }

    /* Tx buffer is required when write bytes is non-zero */
    /* cppcheck-suppress misra-c2012-11.9 */
    if (pu32TxBuf == NULL)
    {
        return I3CS_STS_INVALID_INPUT;
    }

    /* Reset Extend CMD Transmit Data Buffer first */
    i3cs->EXTDBRST = ((1UL << u8TID));
    u32Timeout = (SystemCoreClock / 1000U);
    while ((i3cs->EXTDBRST != 0UL) && (--u32Timeout)) {}
    if (u32Timeout == 0U)
    {
        return I3CS_TIMEOUT_ERR;
    }

    /* cppcheck-suppress misra-c2012-11.9 */
    for (uint32_t i = 0UL; i < ((u16WriteBytes + 3UL) / 4UL); i++)
    {
        i3cs->EXTDAT[u8TID] = pu32TxBuf[i];
    }

    i3cs->EXTCMD[u8TID].WORD2 = ((uint32_t)u16WriteBytes << (uint32_t)I3CS_TGTCMDW2_DATALEN_Pos);
    i3cs->EXTCMD[u8TID].WORD1 =
        (((target_idx & 0xFUL) << I3CS_TGTCMDW1_ADDRIDX_Pos) |
         I3CS_TGTCMDW1_CMDVLD_Msk |
         I3CS_TGTCMDW1_FINITEDL_Msk |
         I3CS_TGTCMDW1_CMDEN);

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Generate IBI Request
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u8MandatoryData The mandatory data byte.
  * @param[in]  u32PayloadData  The payload data.
  * @param[in]  u8PayloadLen    The byte number of payload data. The maximum length is 4 bytes.
  *
  * @retval     I3CS_STS_NO_ERR              No error, IBI request accepted by the Controller
  * @retval     I3CS_STS_INVALID_STATE       Invalid state
  * @retval     I3CS_STS_INVALID_INPUT       Invalid input parameter
  *
  * @details    This API is used to generate an IBI request on the bus.
  */
int32_t I3CS_SendIBIRequest(I3CS_T *i3cs, uint8_t u8MandatoryData, uint32_t u32PayloadData, uint8_t u8PayloadLen)
{
    /* Check if Controller is in busy state */
    if (I3CS_IS_SLAVE_BUSY(i3cs))
    {
        return I3CS_STS_INVALID_STATE;
    }

    /* Check if SIR function enabled */
    if (!(i3cs->SLVEVNTS&I3CS_SLVEVNTS_SIREN_Msk))
    {
        return I3CS_STS_INVALID_STATE;
    }

    /* Check if payload length > 4-bytes */
    if (u8PayloadLen > 4U)
    {
        return I3CS_STS_INVALID_INPUT;
    }

    /* Program IBI payload data, payload length and MDB */
    i3cs->SIR = ((uint32_t)u8PayloadLen << (uint32_t)I3CS_SIR_DATLEN_Pos) | ((uint32_t)u8MandatoryData << (uint32_t)I3CS_SIR_MDB_Pos) | (0U << (uint32_t)I3CS_SIR_CTL_Pos);
    i3cs->SIRDAT = u32PayloadData;

    /* Trigger IBI request */
    /* SIR_EN bit be cleared automatically after the Controller accepts the IBI request or Target unable to issue the IBI request */
    i3cs->SIR |= I3CS_SIR_EN_Msk;

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Disable HJ Generation
  *
  * @param[in]  i3cs                The pointer of the specified I3CS module.
  *
  * @retval     I3CS_STS_NO_ERR      No error
  *
  * @details    This API is used to disable the HJ generation.
  * @note       I3C Target can recognize the ENTDAA CCC after disabling the HJ generation.
  */
int32_t I3CS_DisableHJRequest(I3CS_T *i3cs)
{
    /* HJEN disabled: Target supports ENTDAA CCC */
    i3cs->SLVEVNTS &= ~I3CS_SLVEVNTS_HJEN_Msk;
    i3cs->DEVCTL |= I3CS_DEVCTL_ADAPTIVE_Msk;

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      I3CS Response Error Recovery
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u32RespStatus   Response error status from the response queue.
  *
  * @return     I3CS_STS_NO_ERR
  *
  * @details    This API is used to perform error recovery then the I3C Target can leave Halt(Busy) state.
  * @note       The RESUME operation is completed after a GETSTATUS CCC is received or the specified Controller operation is successfully.
  */
int32_t I3CS_RespErrorRecovery(I3CS_T *i3cs, uint32_t u32RespStatus)
{
    if (u32RespStatus != 0U)
    {
        if (I3CS_IS_SLAVE_BUSY(i3cs))
        {
            int32_t i32Ret;

            switch (u32RespStatus)
            {
                case I3CS_RESP_CRC_ERR:
                case I3CS_RESP_PARITY_ERR:
                case I3CS_RESP_FRAME_ERR:
                case I3CS_RESP_FLOW_ERR:
                    /* Reset RX FIFO -> apply resume */
                    i32Ret = I3CS_ResetAndResume(i3cs, I3CS_RESET_RX_BUF, TRUE);
                    break;

                case I3CS_RESP_MASTER_TERMINATE_ERR:
                    /* Reset TX FIFO and CMDQ Queue -> apply resume */
                    i32Ret = I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, TRUE);
                    break;

                default:
                    /* Reset all FIFO and Queue */
                    i32Ret = I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, FALSE);
                    break;
            }

            if (i32Ret != I3CS_STS_NO_ERR)
            {
                return i32Ret;
            }
        }
    }

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Process Interrupt Events except Response Ready interrupt
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u32IntMask      The interrupt status mask.
  *
  * @retval     i32Ret          Process status
  *
  * @details    This function is used for Target to process interrupt events except Response Ready interrupt.
  *
  */
int32_t I3CS_ProcessNoneRespInt(I3CS_T *i3cs, uint32_t u32IntMask)
{
    int32_t i32Ret = I3CS_STS_NO_ERR;

    if (u32IntMask & I3CS_INTSTS_DA_ASSIGNED)
    {
        I3CS_DrvMsg("[ Set I3C Dynamic Address 0x%02x ]\n\n", (uint32_t)I3CS_GET_I3CS_DA(i3cs));
    }
    if (u32IntMask & I3CS_INTSTS_TRANSFER_ERR)
    {
        I3CS_DrvMsg("[ Transfer error ]\n\n");
    }
    if (u32IntMask & I3CS_INTSTS_READ_REQUEST)
    {
        I3CS_DrvMsg("[ Master read request event ]\n\n");
    }
    if (u32IntMask & I3CS_INTSTS_CCC_UPDATED)
    {
        I3CS_DrvMsg("[ CCC Updated event ]\n");
        if ((i3cs->SLVEVNTS & I3CS_SLVEVNTS_MWLUPD_Msk) || (i3cs->SLVEVNTS & I3CS_SLVEVNTS_MRLUPD_Msk))
        {
            if (i3cs->SLVEVNTS & I3CS_SLVEVNTS_MWLUPD_Msk)
            {
                i3cs->SLVEVNTS = I3CS_SLVEVNTS_MWLUPD_Msk;
                I3CS_DrvMsg("\t* Updated MWL to 0x%x\n\n", (uint32_t)((i3cs->SLVMXLEN&I3CS_SLVMXLEN_MWL_Msk) >> I3CS_SLVMXLEN_MWL_Pos));
                i3cs->SLVEVNTS = I3CS_SLVEVNTS_MWLUPD_Msk;
                I3CS_DrvMsg("\t* Updated MWL to 0x%x\n\n", (uint32_t)((i3cs->SLVMXLEN&I3CS_SLVMXLEN_MWL_Msk) >> I3CS_SLVMXLEN_MWL_Pos));
            }
            if (i3cs->SLVEVNTS & I3CS_SLVEVNTS_MRLUPD_Msk)
            {
                i3cs->SLVEVNTS = I3CS_SLVEVNTS_MRLUPD_Msk;
                I3CS_DrvMsg("\t* Updated MRL to 0x%x\n\n", (uint32_t)((i3cs->SLVMXLEN&I3CS_SLVMXLEN_MRL_Msk) >> I3CS_SLVMXLEN_MRL_Pos));
                /* Reset Data and Queue FIFO -> apply resume */
                i32Ret = I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, TRUE);
            }
        }
        else
        {
            I3CS_DrvMsg("\t* Updated - ENTAS%d\n", (uint32_t)((i3cs->SLVEVNTS&I3CS_SLVEVNTS_ACTSTATE_Msk) >> I3CS_SLVEVNTS_ACTSTATE_Pos));
            I3CS_DrvMsg("\t* Updated - HJEN %d\n", (uint32_t)((i3cs->SLVEVNTS&I3CS_SLVEVNTS_HJEN_Msk) >> I3CS_SLVEVNTS_HJEN_Pos));
            I3CS_DrvMsg("\t* Updated - SIREN %d\n", (uint32_t)((i3cs->SLVEVNTS&I3CS_SLVEVNTS_SIREN_Msk) >> I3CS_SLVEVNTS_SIREN_Pos));
        }
    }
    if (u32IntMask & I3CS_INTSTS_IBI_UPDATED)
    {
        I3CS_DrvMsg("[ IBI Request status ]\n");
        if ((i3cs->SIRRESP & I3CS_SIRRESP_IBISTS_Msk) == I3CS_IBI_ACCEPTED)
        {
            /* IBI accepted by the Master */
            I3CS_DrvMsg("\t* IBI accepted by the Master\n\n");
        }
        else if ((i3cs->SIRRESP & I3CS_SIRRESP_IBISTS_Msk) == I3CS_IBI_MASTER_TERMINATE)
        {
            /* IBI master early terminate */
            I3CS_DrvMsg("\t* The Master early terminate\n\n");
            /* Clear Data and Queue FIFO */
            i32Ret = I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, FALSE);
        }
        else if ((i3cs->SIRRESP & I3CS_SIRRESP_IBISTS_Msk) == I3CS_IBI_NOT_ATTEMPTED)
        {
            /* IBI NOT attempted */
            I3CS_DrvMsg("\t* IBI NOT attempted\n\n");
        }
        else
        {
            I3CS_DrvMsg("\t* Unexpected IBI status\n\n");
        }
    }

    return i32Ret;
}

/**
  * @brief      Process Response Error Event
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u32RespStatus   Response error status from the response queue
  *
  * @return     I3CS_STS_NO_ERR
  * @return     i32Ret          Error status
  *
  * @details    This API is used to process the response error event and perform error recovery.
  *
  */
int32_t I3CS_ProcessRespError(I3CS_T *i3cs, uint32_t u32RespStatus)
{
    I3CS_DrvMsg("[ Resp Error 0x%x] ", (u32RespStatus >> I3CS_RESPQUE_ERRSTS_Pos));

    if (u32RespStatus == I3CS_RESP_CRC_ERR)
    {
        I3CS_DrvMsg("CRC error\n");
    }
    else if (u32RespStatus == I3CS_RESP_PARITY_ERR)
    {
        I3CS_DrvMsg("Parity error\n");
    }
    else if (u32RespStatus == I3CS_RESP_FRAME_ERR)
    {
        I3CS_DrvMsg("Frame error\n");
    }
    else if (u32RespStatus == I3CS_RESP_FLOW_ERR)
    {
        I3CS_DrvMsg("Underflow/Overflow error\n");
    }
    else if (u32RespStatus == I3CS_RESP_SDA_STUCK_ERR)
    {
        I3CS_DrvMsg("SDA Stuck error\n");
    }
    else if (u32RespStatus == I3CS_RESP_MASTER_TERMINATE_ERR)
    {
        I3CS_DrvMsg("Master early termination error\n");
    }
    else if (u32RespStatus == I3CS_RESP_PEC_ERR)
    {
        I3CS_DrvMsg("PEC error\n");
    }
    else
    {
        I3CS_DrvMsg("Undefined status\n");
    }

    if (I3CS_IS_PROTOCOL_ERR(i3cs))
    {
        I3CS_DrvMsg("[ Device Protocol Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_UNDERFLOW_ERR(i3cs))
    {
        I3CS_DrvMsg("[ Device Underflow Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_OVERFLOW_ERR(i3cs))
    {
        I3CS_DrvMsg("[ Device Overflow Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_DATA_NOT_READY(i3cs))
    {
        I3CS_DrvMsg("[ Device Data Not Ready Status ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_BUFFER_NOT_AVAIL(i3cs))
    {
        I3CS_DrvMsg("[ Device Buffer Not Available Status ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_FRAME_ERR(i3cs))
    {
        I3CS_DrvMsg("[ Device Frame Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }

    if (I3CS_IS_SLAVE_BUSY(i3cs))
    {
        int32_t i32Ret;

        I3CS_DrvMsg("[ Device Slave Busy Status ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
        I3CS_DrvMsg("\tPerform FIFO/Queue reset then wait RESUME complete ... ");
        i32Ret = I3CS_RespErrorRecovery(i3cs, u32RespStatus);
        if (i32Ret != I3CS_STS_NO_ERR)
        {
            return i32Ret;
        }
        I3CS_DrvMsg("done.\n\n");
    }

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Trigger Target In-Band Interrupt Request
  *
  * @param[in]  i3cs            The pointer of the specified I3CS module.
  * @param[in]  u8MDB           The mandatory data byte.
  * @param[in]  u32PLData       The payload data.
  * @param[in]  u32PLLen        The byte number of payload data. The maximum length is 4 bytes.
  *
  * @retval     I3CS_STS_NO_ERR     No error, IBI request accepted by the Controller
  * @retval     != 0UL              IBI request rejected by the Controller
  *
  * @details    This API is used to trigger an IBI request on the bus.
  * @note       The I3C Target can only generate an IBI request when the Controller is in the idle state and the SIR function is enabled.
  *
  */
int32_t I3CS_ProcessIBI(I3CS_T *i3cs, uint8_t u8MDB, uint32_t u32PLData, uint8_t u8PLLen)
{
    I3CS_DrvMsg("\nSend IBI MDB 0x%02x and Payload %d-bytes 0x%02x-0x%02x-0x%02x-0x%02x to Master.\n",
        u8MDB, u8PLLen, ((u32PLData >> 0U) & 0xFFUL), ((u32PLData >> 8U) & 0xFFUL), ((u32PLData >> 16U) & 0xFFUL), ((u32PLData >> 24U) & 0xFFUL));

    if (I3CS_SendIBIRequest(i3cs, u8MDB, u32PLData, u8PLLen) != I3CS_STS_NO_ERR)
    {
        I3CS_DrvMsg("\n\tIBI request has error.\n\n");
        return (~I3CS_STS_NO_ERR);
    }

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Process Target Send Result
  *
  * @param[in]  i3cs        The pointer of the specified I3CS module.
  *
  * @retval     I3CS_STS_NO_ERR     No error
  * @retval     != 0UL              Error status
  *
  * @details    This API is used to process the Target send result and check if any error occurred.
  * @note       The application can reset Queues and FIFO only when the Target is disabled or
  *             when the Target is in Halt state(I3CS_CCCDEVS[9] SLVBUSY = 1) after any error occurred from the I3C Controller request.
  *
  */
int32_t I3CS_ProcessSendResult(I3CS_T *i3cs)
{
    int32_t iErr = I3CS_STS_NO_ERR;
    uint32_t i;
    uint32_t u32CMDDoneBitMsk;

    u32CMDDoneBitMsk = i3cs->EXTCMDFS;

    /* Process Tx Response */
    for (i = 0U; i < 4UL; i++)
    {
        /* Check if valid finished cmd */
        if ((u32CMDDoneBitMsk & (1UL << i)) != 0UL)
        {
            uint32_t err_sts;
            uint32_t dat_len;
            uint32_t tgt;
            uint32_t CmdRegVal[2];

            CmdRegVal[0] = i3cs->EXTCMD[i].WORD1;
            CmdRegVal[1] = i3cs->EXTCMD[i].WORD2;

            err_sts = (CmdRegVal[0] & I3CS_TGTCMDW1_ERRSTS_Msk);
            dat_len = ((CmdRegVal[1] & I3CS_TGTCMDW2_DATALEN_Msk) >> I3CS_TGTCMDW2_DATALEN_Pos);

            tgt = ((CmdRegVal[0] & I3CS_TGTCMDW1_ADDRIDX_Msk) >> I3CS_TGTCMDW1_ADDRIDX_Pos);

            if (err_sts == I3CS_TGTCMDSTS_NO_ERR)
            {
                I3CS_DrvMsg("\t[ EXTCMD no ERROR ]\n");
                I3CS_DrvMsg("\t[ %s Read ]\n", ((CmdRegVal[0] & I3CS_TGTCMDW1_CCC_Msk) == 0UL) ? "Private" : "CCC Direct");

                if (CmdRegVal[0] & I3CS_TGTCMDW1_FINITEDL_Msk)   //Finite length transfer
                {
                    I3CS_DrvMsg("\t[ Target-%d, Remains %d-bytes ]\n", tgt, dat_len);
                }
                else
                {
                    I3CS_DrvMsg("\t[ Target-%d, Transfer %d-bytes ]\n", tgt, dat_len);
                }
            }
            else
            {
                I3CS_DrvMsg("\t[ EXTCMD ERROR Status : 0x%08x ] (CMD W1: 0x%08x)\n", err_sts, CmdRegVal[0]);
                iErr = err_sts;
                if (i3cs->CCCDEVS & I3CS_CCCDEVS_SLVBUSY_Msk)
                {
                    int32_t i32Ret;

                    I3CS_DrvMsg("\t# Target Busy \n");
                    i32Ret = I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, TRUE);
                    if (i32Ret != I3CS_STS_NO_ERR)
                    {
                        iErr = i32Ret;
                    }
                }
            }
        }
    }

    return  iErr;
}

/*@}*/ /* end of group I3CS_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group I3CS_Driver */

/*@}*/ /* end of group Standard_Driver */
