/**************************************************************************//**
 * @file     i3cs.h
 * @version  V3.00
 * @brief    I3C Slave driver header file.
 *           This header provides compatibility with existing NUC1263 sample code and is intended to operate together with the i3cs.c source file.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2026 Nuvoton Technology Corp. All rights reserved.
 *****************************************************************************/
#ifndef __I3CS_H__
#define __I3CS_H__

#ifdef __cplusplus
extern "C"
{
#endif


/** @addtogroup Standard_Driver Standard Driver
  @{
*/

/** @addtogroup I3CS_Driver I3CS Driver
  @{
*/


/** @addtogroup I3CS_EXPORTED_CONSTANTS I3CS Exported Constants
  @{
*/
/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Maximum RX/TX FIFO and Response/Command Queue Constant Definitions                                */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_DEVICE_RESP_QUEUE_CNT          (4UL)  /*!< Maximum Response Queue count of I3CS */
#define I3CS_DEVICE_RX_BUF_CNT              (32UL) /*!< Maximum RX FIFO count of I3CS */
#define I3CS_DEVICE_EXTTX_BUF_CNT           (4UL)  /*!< Maximum Extended TX FIFO count of I3CS */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Support ENTDAA CCC or Hot-Join Generation Constant Definitions                                    */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_SUPPORT_ENTDAA                 (0UL)   /*!< Support to receive ENTDAA CCC */
#define I3CS_SUPPORT_ADAPTIVE_HJ            (1UL)   /*!< Support to initiate Hot-Join after receiving broadcast header 7'h7E */
#define I3CS_SUPPORT_IMMEDIATE_HJ           (2UL)   /*!< Support to initiate Hot-Join immediately after I3C controller enabled */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Target In-Band Interrupt Type Constant Definitions                                                */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_IBI_TYPE_TIR                   (0U)  /*!< Target issues In-Band Interrupt request */
#define I3CS_IBI_TYPE_TS                    (2U)  /*!< Target issues Time Stamp event */
#define I3CS_IBI_TYPE_HJ                    (3U)  /*!< Target issues Hot-Join (HJ) request*/

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Status in Extended Response Queue Constant Definitions                                            */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_RESPQUE_ATTR_Pos               (0U)
#define I3CS_RESPQUE_ATTR_Msk               (0x7UL << I3CS_RESPQUE_ATTR_Pos)
#define I3CS_RESPQUE_LAST_Pos               (3U)
#define I3CS_RESPQUE_LAST_Msk               (0x1UL << I3CS_RESPQUE_LAST_Pos)
#define I3CS_RESPQUE_FIRST_Pos              (4U)
#define I3CS_RESPQUE_FIRST_Msk              (0x1UL << I3CS_RESPQUE_FIRST_Pos)
#define I3CS_RESPQUE_DEFTGTS_Pos            (5U)
#define I3CS_RESPQUE_DEFTGTS_Msk            (0x1UL << I3CS_RESPQUE_DEFTGTS_Pos)
#define I3CS_RESPQUE_CCCWR_Pos              (7U)
#define I3CS_RESPQUE_CCCWR_Msk              (0x1UL << I3CS_RESPQUE_CCCWR_Pos)
#define I3CS_RESPQUE_ERRSTS_Pos             (8U)
#define I3CS_RESPQUE_ERRSTS_Msk             (0xFUL << I3CS_RESPQUE_ERRSTS_Pos)
#define I3CS_RESPQUE_CMDSIZE_Pos            (12U)
#define I3CS_RESPQUE_CMDSIZE_Msk            (0xFUL << I3CS_RESPQUE_CMDSIZE_Pos)
#define I3CS_RESPQUE_TID_Pos                (16U)
#define I3CS_RESPQUE_TID_Msk                (0x1FUL << I3CS_RESPQUE_TID_Pos)
#define I3CS_RESPQUE_DATLEN_Pos             (24U)
#define I3CS_RESPQUE_DATLEN_Msk             (0xFFUL << I3CS_RESPQUE_DATLEN_Pos)
#define I3CS_RESP_NO_ERR                    (0UL << I3CS_RESPQUE_ERRSTS_Pos)      /*!< No Error */
#define I3CS_RESP_CRC_ERR                   (1UL << I3CS_RESPQUE_ERRSTS_Pos)      /*!< CRC Error (Controller write in DDR mode) */
#define I3CS_RESP_PARITY_ERR                (2UL << I3CS_RESPQUE_ERRSTS_Pos)      /*!< Parity Error (Controller write in both DDR and SDR mode) */
#define I3CS_RESP_FRAME_ERR                 (3UL << I3CS_RESPQUE_ERRSTS_Pos)      /*!< Frame Error (Controller write in HDR mode) */
#define I3CS_RESP_FLOW_ERR                  (6UL << I3CS_RESPQUE_ERRSTS_Pos)      /*!< Underflow/Overflow Error */
#define I3CS_RESP_SDA_STUCK_ERR             (8UL << I3CS_RESPQUE_ERRSTS_Pos)      /*!< SDA Stuck Error */
#define I3CS_RESP_MASTER_TERMINATE_ERR      (10UL << I3CS_RESPQUE_ERRSTS_Pos)     /*!< Controller early terminal Error */
#define I3CS_RESP_PEC_ERR                   (12UL << I3CS_RESPQUE_ERRSTS_Pos)     /*!< PEC Error */
#define I3CS_RESP_INITIAL_VALUE             (0xFFFFFFFFUL)                        /*!< Initial value */

/** @cond       */
#define I3CS_SLVEVNTS_ACTSTATE_Pos          (4U)                                    /*!< I3CS_T::SLVEVNTS: Activity State Status Position */
#define I3CS_SLVEVNTS_ACTSTATE_Msk          (0x3UL << I3CS_SLVEVNTS_ACTSTATE_Pos)   /*!< I3CS_T::SLVEVNTS: Activity State Status Mask */
/** @endcond    */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Extended Transmit Command Data Structure Constant Definitions                                     */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_TGTCMDW1_CMDATTR_Pos           (0U)
#define I3CS_TGTCMDW1_CMDATTR_Msk           (0x7UL << I3CS_TGTCMDW1_CMDATTR_Pos)
#define I3CS_TGTCMDW1_FINITEDL_Pos          (6U)
#define I3CS_TGTCMDW1_FINITEDL_Msk          (0x1UL << I3CS_TGTCMDW1_FINITEDL_Pos)
#define I3CS_TGTCMDW1_BTDLEN_Pos            (7U)
#define I3CS_TGTCMDW1_BTDLEN_Msk            (0x1UL << I3CS_TGTCMDW1_BTDLEN_Pos)
#define I3CS_TGTCMDW1_ERRSTS_Pos            (8U)
#define I3CS_TGTCMDW1_ERRSTS_Msk            (0xFFUL << I3CS_TGTCMDW1_ERRSTS_Pos)
#define I3CS_TGTCMDW1_CMDVLD_Pos            (16U)
#define I3CS_TGTCMDW1_CMDVLD_Msk            (0x1UL << I3CS_TGTCMDW1_CMDVLD_Pos)
#define I3CS_TGTCMDW1_CCC_Pos               (24U)
#define I3CS_TGTCMDW1_CCC_Msk               (0x1UL << I3CS_TGTCMDW1_CCC_Pos)
#define I3CS_TGTCMDW1_ADDRMSK_Pos           (25U)
#define I3CS_TGTCMDW1_ADDRMSK_Msk           (0x3UL << I3CS_TGTCMDW1_ADDRMSK_Pos)
#define I3CS_TGTCMDW1_ADDRIDX_Pos           (28U)
#define I3CS_TGTCMDW1_ADDRIDX_Msk           (0xFUL << I3CS_TGTCMDW1_ADDRIDX_Pos)
#define I3CS_TGTCMDW2_CCCHEAD_Pos           (0U)
#define I3CS_TGTCMDW2_CCCHEAD_Msk           (0xFFUL << I3CS_TGTCMDW2_CCCHEAD_Pos)
#define I3CS_TGTCMDW2_DEFBYTE_Pos           (8U)
#define I3CS_TGTCMDW2_DEFBYTE_Msk           (0xFFUL << I3CS_TGTCMDW2_DEFBYTE_Pos)
#define I3CS_TGTCMDW2_DATALEN_Pos           (16U)
#define I3CS_TGTCMDW2_DATALEN_Msk           (0xFFFFUL << I3CS_TGTCMDW2_DATALEN_Pos)
#define I3CS_TGTCMDW2_BTCMD0_Pos            (0U)
#define I3CS_TGTCMDW2_BTCMD0_Msk            (0xFFUL << I3CS_TGTCMDW2_BTCMD0_Pos)
#define I3CS_TGTCMDW2_BTCMD1_Pos            (8U)
#define I3CS_TGTCMDW2_BTCMD1_Msk            (0xFFUL << I3CS_TGTCMDW2_BTCMD1_Pos)
#define I3CS_TGTCMDW2_BTCMD2_Pos            (16U)
#define I3CS_TGTCMDW2_BTCMD2_Msk            (0xFFUL << I3CS_TGTCMDW2_BTCMD2_Pos)
#define I3CS_TGTCMDW2_BTCMD3_Pos            (24U)
#define I3CS_TGTCMDW2_BTCMD3_Msk            (0xFFUL << I3CS_TGTCMDW2_BTCMD3_Pos)
#define I3CS_TGTCMDW3_BTDL_Pos              (0U)
#define I3CS_TGTCMDW3_BTDL_Msk              (0x7FFFFFUL << I3CS_TGTCMDW3_BTDL_Pos)
#define I3CS_TGTCMDW1_CMDEN                 (1UL << I3CS_TGTCMDW1_CMDATTR_Pos)
#define I3CS_TGTCMDSTS_NO_ERR               (0UL << I3CS_TGTCMDW1_ERRSTS_Pos)         /*!< No Error */
#define I3CS_TGTCMDSTS_CRC_ERR              (1UL << I3CS_TGTCMDW1_ERRSTS_Pos)         /*!< CRC Error (Controller write in DDR mode) */
#define I3CS_TGTCMDSTS_PARITY_ERR           (2UL << I3CS_TGTCMDW1_ERRSTS_Pos)         /*!< Parity Error (Controller write in both DDR and SDR mode) */
#define I3CS_TGTCMDSTS_FRAME_ERR            (3UL << I3CS_TGTCMDW1_ERRSTS_Pos)         /*!< Frame Error (Controller write in HDR mode) */
#define I3CS_TGTCMDSTS_FLOW_ERR             (6UL << I3CS_TGTCMDW1_ERRSTS_Pos)         /*!< Underflow/Overflow Error */
#define I3CS_TGTCMDSTS_SDA_STUCK_ERR        (8UL << I3CS_TGTCMDW1_ERRSTS_Pos)         /*!< SDA Stuck Error */
#define I3CS_TGTCMDSTS_CONTROLLER_TERMINATE_ERR   (10UL << I3CS_TGTCMDW1_ERRSTS_Pos)  /*!< Controller early terminal Error */
#define I3CS_TGTCMDSTS_PEC_ERR              (12UL << I3CS_TGTCMDW1_ERRSTS_Pos)        /*!< PEC Error */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Reset Operation Constant Definitions                                                              */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_RESET_RESP_QUEUE               (I3CS_RSTCTL_RESPRST_Msk)                    /*!< Response Queue software reset */
#define I3CS_RESET_RX_BUF                   (I3CS_RSTCTL_RXRST_Msk)                      /*!< RX FIFO buffer software reset */
#define I3CS_RESET_ALL_QUEUE_AND_BUF        (I3CS_RESET_RESP_QUEUE | I3CS_RESET_RX_BUF)	 /*!< Response Queue and RX FIFO buffer software reset */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Interrupt Status Constant Definitions                                                             */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_INTSTS_RX_THLD                  (I3CS_INTSTS_RXTH_Msk)     /*!< RX FIFO received count threshold status */
#define I3CS_INTSTS_RESPQ_READY              (I3CS_INTSTS_RESPRDY_Msk)  /*!< Response Queue received count threshold status */
#define I3CS_INTSTS_CCC_UPDATED              (I3CS_INTSTS_CCCUPD_Msk)   /*!< CCC register value updated status */
#define I3CS_INTSTS_DA_ASSIGNED              (I3CS_INTSTS_DAA_Msk)      /*!< Dynamic Address assigned status */
#define I3CS_INTSTS_TRANSFER_ERR             (I3CS_INTSTS_TFRERR_Msk)   /*!< Transfer error status */
#define I3CS_INTSTS_READ_REQUEST             (I3CS_INTSTS_READREQ_Msk)  /*!< Read request received status */
#define I3CS_INTSTS_IBI_UPDATED              (I3CS_INTSTS_IBIUPD_Msk)   /*!< IBI request status */
#define I3CS_INTSTS_START_DETECTED           (I3CS_INTSTS_STADET_Msk)   /*!< START Detection status */
#define I3CS_INTSTS_TGTRST_DETECTED          (I3CS_INTSTS_RSTPTDET_Msk) /*!< Target Reset Pattern Detection status */
#define I3CS_INTSTS_GRPDA_ASSIGNED           (I3CS_INTSTS_GRPADDRA_Msk) /*!< Group Address Assigned status */
#define I3CS_INTSTS_SDA_RELEASED             (I3CS_INTSTS_SDARES_Msk)   /*!< SDA Released From Stuck State status */
#define I3CS_INTSTS_EXTCMD_FINISHED          (I3CS_INTSTS_EXTFINS_Msk)  /*!< EXTCMD Has Finished status */
#define I3CS_INTSTS_EXTCMD_TX_EMPTY_THLD     (I3CS_INTSTS_EXTTXTH_Msk)  /*!< EXTCMD Transmit Buffer Threshold status */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Interrupt Enable Constant Definitions                                                             */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_INTEN_RX_THLD                   (I3CS_INTEN_RXTH_Msk)      /*!< Enable RX FIFO received count threshold interrupt */
#define I3CS_INTEN_RESPQ_READY               (I3CS_INTEN_RESPRDY_Msk)   /*!< Enable Response Queue received count threshold interrupt */
#define I3CS_INTEN_CCC_UPDATED               (I3CS_INTEN_CCCUPD_Msk)    /*!< Enable CCC register value updated interrupt */
#define I3CS_INTEN_DA_ASSIGNED               (I3CS_INTEN_DAA_Msk)       /*!< Enable Dynamic Address Assigned interrupt */
#define I3CS_INTEN_TRANSFER_ERR              (I3CS_INTEN_TFRERR_Msk)    /*!< Enable transfer error interrupt */
#define I3CS_INTEN_READ_REQUEST              (I3CS_INTEN_READREQ_Msk)   /*!< Enable read request received interrupt */
#define I3CS_INTEN_IBI_UPDATED               (I3CS_INTEN_IBIUPD_Msk)    /*!< Enable IBI request interrupt */
#define I3CS_INTEN_START_DETECTED            (I3CS_INTEN_STADET_Msk)    /*!< Enable START Detection interrupt */
#define I3CS_INTEN_TGTRST_DETECTED           (I3CS_INTEN_RSTPTDET_Msk)  /*!< Enable Target Reset Pattern Detection interrupt */
#define I3CS_INTEN_GRPDA_ASSIGNED            (I3CS_INTEN_GRPADDRA_Msk)  /*!< Enable Group Address Assigned interrupt */
#define I3CS_INTEN_SDA_RELEASED              (I3CS_INTEN_SDARES_Msk)    /*!< Enable SDA Released From Stuck State interrupt */
#define I3CS_INTEN_EXTCMD_FINISHED           (I3CS_INTEN_EXTFINS_Msk)   /*!< Enable EXTCMD Has Finished interrupt */
#define I3CS_INTEN_EXTCMD_TX_EMPTY_THLD      (I3CS_INTEN_EXTTXTH_Msk)   /*!< Enable EXTCMD Transmit Buffer Threshold interrupt */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS IBI Response Status Constant Definitions                                                          */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_IBI_ACCEPTED                    (1UL << I3CS_SIRRESP_IBISTS_Pos) /*!< IBI request accepted by the Controller */
#define I3CS_IBI_CONTROLLER_TERMINATE        (2UL << I3CS_SIRRESP_IBISTS_Pos) /*!< IBI request early terminate by the Controller */
#define I3CS_IBI_MASTER_TERMINATE            (2UL << I3CS_SIRRESP_IBISTS_Pos) /*!< IBI request early terminate by the Master */
#define I3CS_IBI_NOT_ATTEMPTED               (3UL << I3CS_SIRRESP_IBISTS_Pos) /*!< IBI request not attempted */

/*---------------------------------------------------------------------------------------------------------*/
/*  I3CS Operation Return Status Constant Definitions                                                      */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS_STS_NO_ERR                      (0L)        /*!< Return no error */
#define I3CS_STS_SUCCESS                     (0L)        /*!< Return success */
#define I3CS_TIMEOUT_ERR                     (-1L)       /*!< I3C operation abort due to timeout error */
#define I3CS_STS_TX_FULL                     (-2L)       /*!< Return TX FIFO full */
#define I3CS_STS_CMDQ_FULL                   (-3L)       /*!< Return Command Queue full */
#define I3CS_STS_RESPQ_EMPTY                 (-4L)       /*!< Return Response Queue empty */
#define I3CS_STS_DMA_ERR                     (-5L)       /*!< Return DMA error */
#define I3CS_STS_RESPQ_NOT_FIRST             (-6L)       /*!< Return Response Queue Not FIRST */
#define I3CS_STS_INVALID_INPUT               (-1000L)    /*!< Return invalid input parameter */
#define I3CS_STS_INVALID_STATE               (-2000L)    /*!< Return invalid/unexpected state */

/*@}*/ /* end of group I3CS_EXPORTED_CONSTANTS */


/** @addtogroup I3CS_EXPORTED_FUNCTIONS I3CS Exported Functions
  @{
*/

/**
  * @brief      Get I2C Static Address
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The I2C Static Address value
  *
  * @details    This macro gets the I2C Static Address.
  */
#define I3CS_GET_I2C_SA(i3cs)               (((i3cs)->DEVADDR & I3CS_DEVADDR_SA_Msk) >> I3CS_DEVADDR_SA_Pos)

/**
  * @brief      Check I2C Static Address is valid
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       I2C Static Address is invalid
  * @retval     1       I2C Static Address is valid
  *
  * @details    This macro checks if the I2C Static Address is valid.
  */
#define I3CS_IS_SA_VALID(i3cs)              ((((i3cs)->DEVADDR & I3CS_DEVADDR_SAVALID_Msk) == I3CS_DEVADDR_SAVALID_Msk) ? 1UL : 0UL)

/**
  * @brief      Get I3CS Dynamic Address
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The I3CS Dynamic Address value
  *
  * @details    This macro gets the I3CS Dynamic Address.
  */
#define I3CS_GET_I3CS_DA(i3cs)              (((i3cs)->DEVADDR & I3CS_DEVADDR_DA_Msk) >> I3CS_DEVADDR_DA_Pos)

/**
  * @brief      Check I3CS Dynamic Address is valid
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       I3CS Dynamic Address is invalid
  * @retval     1       I3CS Dynamic Address is valid
  *
  * @details    This macro checks if the I3CS Dynamic Address is valid.
  */
#define I3CS_IS_DA_VALID(i3cs)              ((((i3cs)->DEVADDR & I3CS_DEVADDR_DAVALID_Msk) == I3CS_DEVADDR_DAVALID_Msk) ? 1UL : 0UL)

/**
  * @brief      Get Response Queue Threshold
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The Response Queue threshold value
  *
  * @details    This macro gets the Response Queue threshold value.
  *             It affects the I3CS_INTSTS[4] RESPRDY (Response Queue Ready Status).
  *             A value of N sets the threshold for N+1 entries to generate a RESPRDY status when N+1 queues received.
  */
#define I3CS_GET_RESPQ_THLD(i3cs)           (((i3cs)->QUETHCTL & I3CS_QUETHCTL_RESPTH_Msk) >> I3CS_QUETHCTL_RESPTH_Pos)

/**
  * @brief      Check Response Queue is Empty
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Response Queue is not empty
  * @retval     1       Response Queue is empty
  *
  * @details    This macro checks if the Response Queue is empty.
  */
#define I3CS_IS_RESPQ_EMPTY(i3cs)           ((((i3cs)->QUESTSLV & I3CS_QUESTSLV_RESPLV_Msk) == 0UL) ? 1UL : 0UL)

/**
  * @brief      Get Response Queue Count
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The number of Response Queue received
  *
  * @details    This macro gets the number of Response Queue received.
  */
#define I3CS_GET_RESPQ_CNT(i3cs)            (((i3cs)->QUESTSLV & I3CS_QUESTSLV_RESPLV_Msk) >> I3CS_QUESTSLV_RESPLV_Pos)

/**
  * @brief      Enable Specified I3CS Interrupt
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  * @param[in]  u32IntSel   Interrupt type select
  *                             - \ref I3CS_INTEN_RX_THLD        : RX FIFO received count threshold interrupt
  *                             - \ref I3CS_INTEN_RESPQ_READY    : Response Queue received count threshold interrupt
  *                             - \ref I3CS_INTEN_CCC_UPDATED    : CCC register value updated interrupt
  *                             - \ref I3CS_INTEN_DA_ASSIGNED    : Dynamic Address Assigned interrupt
  *                             - \ref I3CS_INTEN_TRANSFER_ERR   : Transfer error interrupt
  *                             - \ref I3CS_INTEN_READ_REQUEST   : Read request received interrupt
  *                             - \ref I3CS_INTEN_IBI_UPDATED    : IBI request interrupt
  *                             - \ref I3CS_INTEN_START_DETECTED  : START Detection interrupt
  *                             - \ref I3CS_INTEN_TGTRST_DETECTED : Target Reset Pattern Detection interrupt
  *                             - \ref I3CS_INTEN_GRPDA_ASSIGNED  : Group Address Assigned interrupt
  *                             - \ref I3CS_INTEN_SDA_RELEASED    : SDA Released From Stuck State interrupt
  *                             - \ref I3CS_INTEN_EXTCMD_FINISHED : EXTCMD Has Finished interrupt
  *                             - \ref I3CS_INTEN_EXTCMD_TX_EMPTY_THLD : EXTCMD Transmit Buffer Threshold interrupt
  *
  * @return       None
  *
  * @details      This macro enables specified I3CS interrupts.
  */
#define I3CS_ENABLE_INT(i3cs, u32IntSel)    ((i3cs)->INTEN |= (u32IntSel))

/**
  * @brief      Disable Specified I3CS Interrupt
  *
  * @param[in]  i3cs        The pointer of the specified I3CS module
  * @param[in]  u32IntSel   Interrupt type select
  *                             - \ref I3CS_INTEN_RX_THLD        : RX FIFO received count threshold interrupt
  *                             - \ref I3CS_INTEN_RESPQ_READY    : Response Queue received count threshold interrupt
  *                             - \ref I3CS_INTEN_CCC_UPDATED    : CCC register value updated interrupt
  *                             - \ref I3CS_INTEN_DA_ASSIGNED    : Dynamic Address Assigned interrupt
  *                             - \ref I3CS_INTEN_TRANSFER_ERR   : Transfer error interrupt
  *                             - \ref I3CS_INTEN_READ_REQUEST   : Read request received interrupt
  *                             - \ref I3CS_INTEN_IBI_UPDATED    : IBI request interrupt
  *                             - \ref I3CS_INTEN_START_DETECTED  : START Detection interrupt
  *                             - \ref I3CS_INTEN_TGTRST_DETECTED : Target Reset Pattern Detection interrupt
  *                             - \ref I3CS_INTEN_GRPDA_ASSIGNED  : Group Address Assigned interrupt
  *                             - \ref I3CS_INTEN_SDA_RELEASED    : SDA Released From Stuck State interrupt
  *                             - \ref I3CS_INTEN_EXTCMD_FINISHED : EXTCMD Has Finished interrupt
  *                             - \ref I3CS_INTEN_EXTCMD_TX_EMPTY_THLD : EXTCMD Transmit Buffer Threshold interrupt
  *
  * @return       None
  *
  * @details      This macro disables specified I3CS interrupts.
  */
#define I3CS_DISABLE_INT(i3cs, u32IntSel)   ((i3cs)->INTEN &= ~(u32IntSel))

/**
  * @brief      Get Specified I3CS Interrupt Status
  *
  * @param[in]  i3cs        The pointer of the specified I3CS module
  *
  * @return     Interrupt Status Rregister value
  *
  * @details    This macro get specified I3CS interrupt status.
  */
#define I3CS_GET_INT_STATUS(i3cs)      ((i3cs)->INTSTS)

/**
  * @brief      Clear Specified Interrupt Status
  *
  * @param[in]  i3cs        The pointer of the specified I3CS module
  * @param[in]  u32IntSel   Interrupt type select
  *                             - \ref I3CS_INTSTS_RX_THLD        : RX FIFO received count threshold status
  *                             - \ref I3CS_INTSTS_RESPQ_READY    : Response Queue received count threshold status
  *                             - \ref I3CS_INTSTS_CCC_UPDATED    : CCC register value updated status
  *                             - \ref I3CS_INTSTS_DA_ASSIGNED    : Dynamic Address Assigned status
  *                             - \ref I3CS_INTSTS_TRANSFER_ERR   : Transfer error status
  *                             - \ref I3CS_INTSTS_READ_REQUEST   : Read request received status
  *                             - \ref I3CS_INTSTS_IBI_UPDATED    : IBI request status
  *                             - \ref I3CS_INTSTS_START_DETECTED  : START Detection status
  *                             - \ref I3CS_INTSTS_TGTRST_DETECTED : Target Reset Pattern Detection status
  *                             - \ref I3CS_INTSTS_GRPDA_ASSIGNED  : Group Address Assigned status
  *                             - \ref I3CS_INTSTS_SDA_RELEASED    : SDA Released From Stuck State status
  *                             - \ref I3CS_INTSTS_EXTCMD_FINISHED : EXTCMD Has Finished status
  *                             - \ref I3CS_INTSTS_EXTCMD_TX_EMPTY_THLD : EXTCMD Transmit Buffer Threshold status
  *
  * @return     None
  *
  * @details    This macro clears the specific interrupt status.
  */
#define I3CS_CLEAR_INT_STATUS(i3cs, u32IntSel)  ((i3cs)->INTSTS = (u32IntSel))

/**
  * @brief      Check Specified Interrupt Status Occurred
  *
  * @param[in]  i3cs        The pointer of the specified I3CS module
  * @param[in]  u32IntSel   Interrupt type select
  *                             - \ref I3CS_INTSTS_RX_THLD        : RX FIFO received count threshold status
  *                             - \ref I3CS_INTSTS_RESPQ_READY    : Response Queue received count threshold status
  *                             - \ref I3CS_INTSTS_CCC_UPDATED    : CCC register value updated status
  *                             - \ref I3CS_INTSTS_DA_ASSIGNED    : Dynamic Address Assigned status
  *                             - \ref I3CS_INTSTS_TRANSFER_ERR   : Transfer error status
  *                             - \ref I3CS_INTSTS_READ_REQUEST   : Read request received status
  *                             - \ref I3CS_INTSTS_IBI_UPDATED    : IBI request status
  *                             - \ref I3CS_INTSTS_START_DETECTED  : START Detection status
  *                             - \ref I3CS_INTSTS_TGTRST_DETECTED : Target Reset Pattern Detection status
  *                             - \ref I3CS_INTSTS_GRPDA_ASSIGNED  : Group Address Assigned status
  *                             - \ref I3CS_INTSTS_SDA_RELEASED    : SDA Released From Stuck State status
  *                             - \ref I3CS_INTSTS_EXTCMD_FINISHED : EXTCMD Has Finished status
  *                             - \ref I3CS_INTSTS_EXTCMD_TX_EMPTY_THLD : EXTCMD Transmit Buffer Threshold status
  *
  * @retval     0       Specified interrupts did not occur
  * @retval     1       Specified interrupts occurred
  *
  * @details    This macro checks if the specific interrupts occurred.
  */
#define I3CS_IS_INT_STATUS(i3cs, u32IntSel) ((((i3cs)->INTSTS & (u32IntSel)) == (u32IntSel)) ? 1UL : 0UL)

/**
  * @brief      Clear CCC UPDATED Status
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     None
  *
  * @details    This macro clears CCC UPDATED status.
  */
#define I3CS_CLEAR_CCC_UPDATED_STATUS(i3cs) ((i3cs)->INTSTS = I3CS_INTSTS_CCCUPD_Msk)

/**
  * @brief      Clear Dynamic Address Assigned Status
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     None
  *
  * @details    This macro clears Dynamic Address Assigned status.
  */
#define I3CS_CLEAR_DA_ASSIGNED_STATUS(i3cs) ((i3cs)->INTSTS = I3CS_INTSTS_DAA_Msk)

/**
  * @brief      Clear Transfer Error Status
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     None
  *
  * @details    This macro clears transfer error status.
  */
#define I3CS_CLEAR_TRANSFER_ERR_STATUS(i3cs)    ((i3cs)->INTSTS = I3CS_INTSTS_TFRERR_Msk)

/**
  * @brief      Clear Read Request Received Status
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     None
  *
  * @details    This macro clears read request received status.
  */
#define I3CS_CLEAR_READ_REQUEST_STATUS(i3cs)    ((i3cs)->INTSTS = I3CS_INTSTS_READREQ_Msk)

/**
  * @brief      Clear IBI Request Status
  *
  * @param[in]  i3cs     The pointer of the specified I3CS module
  *
  * @return     None
  *
  * @details    This macro clears IBI request status.
  */
#define I3CS_CLEAR_IBI_UPDATED_STATUS(i3cs)     ((i3cs)->INTSTS = I3CS_INTSTS_IBIUPD_Msk)

/**
  * @brief      Get Response Data
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The data in the Response Queue
  *
  * @details    This macro gets the data from the Response Queue.
  */
#define I3CS_GET_RESP_DATA(i3cs)            ((i3cs)->RESPQUE)

/**
  * @brief      Check Response Status is No Error
  *
  * @param[in]  resp    The received response data
  *
  * @retval     0       Response has error
  * @retval     1       Response has no error
  *
  * @details    This macro checks if response status is error free.
  */
#define I3CS_IS_RESP_NO_ERR(resp)           ((((resp) & I3CS_RESPQUE_ERRSTS_Msk) == 0UL) ? 1UL : 0UL)

/**
  * @brief      Get Data Length
  *
  * @param[in]  resp    The received response data
  *
  * @return     The data length in bytes
  *
  * @details    This macro gets the data length in bytes of Controller write transfer or the remaining length of Controller read Transfer.
  */
#define I3CS_GET_RESP_DATA_LEN(resp)        (((resp) & I3CS_RESPQUE_DATLEN_Msk) >> I3CS_RESPQUE_DATLEN_Pos)

/**
  * @brief      Get Present Transfer Type Status
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The transfer type status in the Present State register
  *
  * @details    This macro gets the transfer type status in the Present State register.
  */
#define I3CS_GET_PRESENT_STATUS(i3cs)       (((i3cs)->PRESENTS & I3CS_PRESENTS_TFRTYPE_Msk) >> I3CS_PRESENTS_TFRTYPE_Pos)

/**
  * @brief      Get Device Operation Status
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The device operation status
  *
  * @details    This macro gets the device operation status,
  *             this data is also used for the I3CS Target sends in response to GETSTATUS CCC by the Controller.
  */
#define I3CS_GET_DEVICE_STATUS(i3cs)        ((i3cs)->CCCDEVS)

/**
  * @brief      Get Pending Interrupt
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @return     The pending interrupt number
  *
  * @details    This macro gets the pending interrupt number.
  */
#define I3CS_GET_PENDING_INT(i3cs)          (((i3cs)->CCCDEVS & I3CS_CCCDEVS_PENDINT_Msk) >> I3CS_CCCDEVS_PENDINT_Pos)

/**
  * @brief      Check Protocol Error Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Protocol error did not occur
  * @retval     1       Protocol error occurred
  *
  * @details    This macro checks if protocol error occurred. This status can be cleared after receiving GETSTATUS CCC.
  */
#define I3CS_IS_PROTOCOL_ERR(i3cs)          ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_PROTERR_Msk) == 0UL) ? 0UL : 1UL)

/**
  * @brief      Check Underflow Error Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Underflow error did not occur
  * @retval     1       Underflow error occurred
  *
  * @details    This macro checks if underflow error occurred. This status can be cleared after receiving GETSTATUS CCC.
  */
#define I3CS_IS_UNDERFLOW_ERR(i3cs)         ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_UDFERR_Msk) == 0UL) ? 0UL : 1UL)

/**
  * @brief      Check Target Busy Status Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Target busy status error did not occur
  * @retval     1       Target busy status occurred
  *
  * @details    This macro checks if Target busy status occurred. This status can be cleared after the RESUME operation is complete.
  */
#define I3CS_IS_SLAVE_BUSY(i3cs)            ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_SLVBUSY_Msk) == 0UL) ? 0UL : 1UL)

/**
  * @brief      Check Overflow Error Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Overflow error did not occur
  * @retval     1       Overflow error occurred
  *
  * @details    This macro checks if overflow error occurred. This status can be cleared after receiving GETSTATUS CCC.
  */
#define I3CS_IS_OVERFLOW_ERR(i3cs)          ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_OVFERR_Msk) == 0UL) ? 0UL : 1UL)

/**
  * @brief      Check Data Not Ready Status Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Data not ready status did not occur
  * @retval     1       Data not ready status occurred
  *
  * @details    This macro checks if data not ready status occurred.
  *             This status can be cleared after receiving GETSTATUS CCC or successful the next Target write transfer.
  */
#define I3CS_IS_DATA_NOT_READY(i3cs)        ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_DATNRDY_Msk) == 0UL) ? 0UL : 1UL)

/**
  * @brief      Check Buffer Not Available Status Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Buffer not available status did not occur
  * @retval     1       Buffer not available status occurred
  *
  * @details    This macro checks if buffer not available status occurred.
  *             This status can be cleared after receiving GETSTATUS CCC or successful the next Target read transfer.
  */
#define I3CS_IS_BUFFER_NOT_AVAIL(i3cs)      ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_BFNAVAIL_Msk) == 0UL) ? 0UL : 1UL)

/**
  * @brief      Check Frame Error Occurred
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     0       Frame error did not occur
  * @retval     1       Frame error occurred
  *
  * @details    This macro checks if frame error occurred. This status can be cleared after receiving GETSTATUS CCC.
  */
#define I3CS_IS_FRAME_ERR(i3cs)             ((((i3cs)->CCCDEVS & I3CS_CCCDEVS_FRAMEERR_Msk) == 0UL) ? 0UL : 1UL)


/*---------------------------------------------------------------------------------------------------------*/
/*  Static Inline Functions                                                                                */
/*---------------------------------------------------------------------------------------------------------*/
/* Declare these inline functions here to avoid MISRA C 2004 rule 8.1 error */
__STATIC_INLINE int32_t I3CS_Enable(I3CS_T *i3cs);
__STATIC_INLINE int32_t I3CS_Disable(I3CS_T *i3cs);

/**
  * @brief      Enable I3CS Controller
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     I3CS_STS_NO_ERR     No error
  * @retval     I3CS_TIMEOUT_ERR    Enable I3C time-out
  *
  * @details    This function is used to enable I3CS controller. \n
  *             It needs some SCL cycles to become active.
  */
__STATIC_INLINE int32_t I3CS_Enable(I3CS_T *i3cs)
{
    uint32_t u32Timeout;

    /* cppcheck-suppress misra-config */
    i3cs->DEVCTL |= I3CS_DEVCTL_ENABLE_Msk;
    u32Timeout = (SystemCoreClock / 1000UL);

    /* cppcheck-suppress misra-config */
    while (((i3cs->DEVCTL & I3CS_DEVCTL_ENABLE_Msk) != I3CS_DEVCTL_ENABLE_Msk) && (--u32Timeout)) {}

    if (u32Timeout == 0UL)
    {
        return I3CS_TIMEOUT_ERR;
    }

    return I3CS_STS_NO_ERR;
}

/**
  * @brief      Disable I3CS Controller
  *
  * @param[in]  i3cs    The pointer of the specified I3CS module
  *
  * @retval     I3CS_STS_NO_ERR     No error
  * @retval     I3CS_TIMEOUT_ERR    Disable I3C time-out
  *
  * @details    This function is used to disable I3CS controller.
  */
__STATIC_INLINE int32_t I3CS_Disable(I3CS_T *i3cs)
{
    uint32_t u32Timeout;

    /* cppcheck-suppress misra-config */
    i3cs->DEVCTL &= ~I3CS_DEVCTL_ENABLE_Msk;
    u32Timeout = (SystemCoreClock / 1000UL);

    /* cppcheck-suppress misra-config */
    while (((i3cs->DEVCTL & I3CS_DEVCTL_ENABLE_Msk) == I3CS_DEVCTL_ENABLE_Msk) && (--u32Timeout)) {}

    if (u32Timeout == 0UL)
    {
        return I3CS_TIMEOUT_ERR;
    }

    return I3CS_STS_NO_ERR;
}

void    I3CS_Open(I3CS_T *i3cs, uint8_t u8StaticAddr, uint32_t u32ModeSel);
int32_t I3CS_ResetAndResume(I3CS_T *i3cs, uint32_t u32ResetMask, uint32_t u32EnableResume);
int32_t I3CS_ParseRespQueue(const I3CS_T *i3cs, uint32_t *pu32RespQ);
int32_t I3CS_SetCmdQueueAndData(I3CS_T *i3cs, uint8_t u8TID, const uint32_t *pu32TxBuf, uint16_t u16WriteBytes);
int32_t I3CS_SendIBIRequest(I3CS_T *i3cs, uint8_t u8MandatoryData, uint32_t u32PayloadData, uint8_t u8PayloadLen);
int32_t I3CS_DisableHJRequest(I3CS_T *i3cs);
int32_t I3CS_RespErrorRecovery(I3CS_T *i3cs, uint32_t u32RespStatus);

int32_t I3CS_ProcessNoneRespInt(I3CS_T *i3cs, uint32_t u32IntMask);
int32_t I3CS_ProcessRespError(I3CS_T *i3cs, uint32_t u32RespStatus);
int32_t I3CS_ProcessIBI(I3CS_T *i3cs, uint8_t u8MDB, uint32_t u32PLData, uint8_t u8PLLen);
int32_t I3CS_ProcessSendResult(I3CS_T *i3cs);

/*@}*/ /* end of group I3CS_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group I3CS_Driver */

/*@}*/ /* end of group Standard_Driver */

#ifdef __cplusplus
}
#endif

#endif //__I3CS_H__
