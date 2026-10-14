/**************************************************************************//**
 * @file     i3cs_reg.h
 * @version  V3.00
 * @brief    I3C Slave (Target) register definition header file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2026 Nuvoton Technology Corp. All rights reserved.
 *****************************************************************************/
#ifndef __I3CS_REG_H__
#define __I3CS_REG_H__

#if defined ( __CC_ARM   )
#pragma anon_unions
#endif


/******************************************************************************/
/*                Device Specific Peripheral registers structures             */
/******************************************************************************/

/** @addtogroup REGISTER Control Register

    @{
*/


/*---------------------- I3CS Serial Interface Controller -------------------------*/
/**
    @addtogroup I3CS I3CS Serial Interface Controller(I3CS)
    Memory Mapped Structure for I3CS Controller
    @{
*/


typedef struct
{
    union
    {
        __IO uint32_t WORD1;        /*!< I3CS Target Mode Extended Command Word 1 Register */
        __IO uint32_t CFG;          /*!< Extended Command Configuration */
    };
    union
    {
        __IO uint32_t WORD2;        /*!< I3CS Target Mode Extended Command Word 2 Register*/
        __IO uint32_t DATA;         /*!< Data Lenght and Defining Byte for Non HDR-BT Transfer */
        __IO uint32_t BTBYTES;      /*!< Command Bytes for HDR-BT Transfer */
    };

    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE;       	/*!< Reserved */
    /// @endcond //HIDDEN_SYMBOLS
} EXTCMD_T;


typedef struct
{
    __IO uint32_t ADDR;                 /*!< I3CS Virtual Target Address Register */
    __IO uint32_t MID;                  /*!< I3CS Virtual Target MIPI Manufacturer ID Register */
    __IO uint32_t PID;                  /*!< I3CS Virtual Target Provisional ID Register */
    __IO uint32_t CHAR;                 /*!< I3CS Virtual Target Characteristic Register */

    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE[4];           /*!< Reserved */
    /// @endcond //HIDDEN_SYMBOLS
} VTGTCFG_T;


typedef struct
{
    __IO uint32_t DEVCTL;               /*!< [0x0000] I3CS Device Control Register */
    __IO uint32_t DEVADDR;              /*!< [0x0004] I3CS Device Address Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE0[2];          /*!< [0x0008] ~ [0x000c] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __I uint32_t  RESPQUE;              /*!< [0x0010] I3CS Response Queue Port Register */
    __IO uint32_t TXRXDAT;              /*!< [0x0014] I3CS Transmit and Receive Data Port Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE1;             /*!< [0x0018] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t QUETHCTL;             /*!< [0x001c] I3CS Queue Threshold Control Register */
    __IO uint32_t DBTHCTL;              /*!< [0x0020] I3CS Data Buffer Threshold Control Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE2[4];          /*!< [0x0024] ~ [0x0030] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t RSTCTL;               /*!< [0x0034] I3CS Reset Control Register */
    __IO uint32_t SLVEVNTS;             /*!< [0x0038] I3CS Target Event Status Register */
    __IO uint32_t INTSTS;               /*!< [0x003c] I3CS Interrupt Status Register */
    __IO uint32_t INTSTSEN;             /*!< [0x0040] I3CS Interrupt Status Enable Register */
    __IO uint32_t INTEN;                /*!< [0x0044] I3CS Interrupt Signal Enable Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE3;             /*!< [0x0048] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __I  uint32_t QUESTSLV;             /*!< [0x004c] I3CS Queue Status Level Register */
    __I  uint32_t DBSTSLV;              /*!< [0x0050] I3CS Data Buffer Status Level Register */
    __I  uint32_t PRESENTS;             /*!< [0x0054] I3CS Present State Register */
    __I  uint32_t CCCDEVS;              /*!< [0x0058] I3CS Target Device Operating Status Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE4[5];          /*!< [0x005c] ~ [0x006c] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t SLVMID;               /*!< [0x0070] I3CS Target MIPI Manufacturer ID Register */
    __IO uint32_t SLVPID;               /*!< [0x0074] I3CS Target Normal Provisional ID Register */
    __IO uint32_t SLVCHAR;              /*!< [0x0078] I3CS Target Characteristic Register */
    __I  uint32_t SLVMXLEN;             /*!< [0x007c] I3CS Target Maximum Write/Read Length Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE5;             /*!< [0x0080] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t MXDS;                 /*!< [0x0084] I3CS Target Maximum Data Speed Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE6;             /*!< [0x0088] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t SIR;                  /*!< [0x008c] I3CS Target Interrupt Request Control Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE7;             /*!< [0x0090] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t SIRDAT;               /*!< [0x0094] I3CS Target Interrupt Request Data Register */
    __IO uint32_t SIRRESP;              /*!< [0x0098] I3CS Target Interrupt Request Response Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE8[2];          /*!< [0x009c] ~ [0x00a0] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __I  uint32_t INSTSTS;              /*!< [0x00a4] I3CS Target Instant Status Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE9[11];         /*!< [0x00a8] ~ [0x00d0] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t BUSFAT;               /*!< [0x00d4] I3CS Bus Free And Available Timing Register */
    __IO uint32_t BUSIDLET;             /*!< [0x00d8] I3CS Target Bus Idle Timing Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE10[4];         /*!< [0x00dc] ~ [0x00e8] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t RELSDA;               /*!< [0x00ec] I3CS Target Release SDA Timing Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE11[16];        /*!< [0x00f0] ~ [0x012c] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __O  uint32_t EXTDAT[4];            /*!< [0x0130] ~ [0x013c] I3CS Target Mode Extended Cpmmand 0 ~ 3 Transfer Data Port Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE12[4];         /*!< [0x0140] ~ [0x014c] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __I  uint32_t EXTTXTHS;             /*!< [0x0150] I3CS Target Mode Extended Command Transmit Threshold Status Register */
    __I  uint32_t EXTDBSL[2];           /*!< [0x0154] ~ [0x0158] I3CS Target Mode Extended Command Transmit Data Buffer Status Level Register 0 ~ 3 */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE13[2];         /*!< [0x015c] ~ [0x0160] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    EXTCMD_T      EXTCMD[4];            /*!< [0x0164] ~ [0x0190] I3CS Target Mode Extended Command 0 ~ 3 Register */
     /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE14[12];        /*!< [0x0194] ~ [0x01c0] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
   __IO uint32_t EXTDBRST;              /*!< [0x01c4] I3CS Target Mode Extended Command Transmit Data Buffer Reset Register */
    __I  uint32_t EXTCMDFS;             /*!< [0x01c8] I3CS Target Mode Extended Command Finished Status Register */
    __IO uint32_t EXTTHLD;              /*!< [0x01cc] I3CS Target Mode Extended Command Transmit and Receive Response Threshold Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE15[4];         /*!< [0x01d0] ~ [0x01dc] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    __IO uint32_t GRPASTS[4];           /*!< [0x01e0] ~ [0x01ec] I3CS Target Mode Group Address 0 ~ 3 Status Register */
    /// @cond HIDDEN_SYMBOLS
    __I  uint32_t RESERVE16[196];       /*!< [0x01f0] ~ [0x04fc] Reserved */
    /// @endcond //HIDDEN_SYMBOLS
    VTGTCFG_T     VTGTCFG[2];           /*!< [0x0500] ~ [0x052c] I3CS Virtual Target 1 ~ 2 Configuration Register */

} I3CS_T;

/**
    @addtogroup I3CS_CONST I3CS Bit Field Definition
    Constant Definitions for I3CS Controller
    @{
*/

/* DEVCTL -----------------------------------------------------------------*/
#define I3CS_DEVCTL_PENDINT_Pos    (3U)                                         /*!< I3CS_T::DEVCTL: PENDINT Position */
#define I3CS_DEVCTL_PENDINT_Msk    (0xFUL << I3CS_DEVCTL_PENDINT_Pos)           /*!< I3CS_T::DEVCTL: PENDINT Mask */

#define I3CS_DEVCTL_TSCAUTO_Pos    (12U)                                        /*!< I3CS_T::DEVCTL: TSCAUTO Position */
#define I3CS_DEVCTL_TSCAUTO_Msk    (0x1UL << I3CS_DEVCTL_TSCAUTO_Pos)           /*!< I3CS_T::DEVCTL: TSCAUTO Mask */

#define I3CS_DEVCTL_IBIPSIZE_Pos   (16U)                                        /*!< I3CS_T::DEVCTL: IBIPSIZE Position */
#define I3CS_DEVCTL_IBIPSIZE_Msk   (0xFFUL << I3CS_DEVCTL_IBIPSIZE_Pos)         /*!< I3CS_T::DEVCTL: IBIPSIZE Mask */

#define I3CS_DEVCTL_IDLECNT_Pos    (24U)                                        /*!< I3CS_T::DEVCTL: IDLECNT Position */
#define I3CS_DEVCTL_IDLECNT_Msk    (0x3UL << I3CS_DEVCTL_IDLECNT_Pos)           /*!< I3CS_T::DEVCTL: IDLECNT Mask */

#define I3CS_DEVCTL_TPECEN_Pos     (26U)                                        /*!< I3CS_T::DEVCTL: TPECEN Position */
#define I3CS_DEVCTL_TPECEN_Msk     (0x1UL << I3CS_DEVCTL_TPECEN_Pos)            /*!< I3CS_T::DEVCTL: TPECEN Mask */

#define I3CS_DEVCTL_ADAPTIVE_Pos   (27U)                                        /*!< I3CS_T::DEVCTL: ADAPTIVE Position */
#define I3CS_DEVCTL_ADAPTIVE_Msk   (0x1UL << I3CS_DEVCTL_ADAPTIVE_Pos)          /*!< I3CS_T::DEVCTL: ADAPTIVE Mask */

#define I3CS_DEVCTL_RESUME_Pos     (30U)                                        /*!< I3CS_T::DEVCTL: RESUME Position */
#define I3CS_DEVCTL_RESUME_Msk     (0x1UL << I3CS_DEVCTL_RESUME_Pos)            /*!< I3CS_T::DEVCTL: RESUME Mask */

#define I3CS_DEVCTL_ENABLE_Pos     (31U)                                        /*!< I3CS_T::DEVCTL: ENABLE Position */
#define I3CS_DEVCTL_ENABLE_Msk     (0x1UL << I3CS_DEVCTL_ENABLE_Pos)            /*!< I3CS_T::DEVCTL: ENABLE Mask */

/* DEVADDR -----------------------------------------------------------------*/
#define I3CS_DEVADDR_SA_Pos        (0U)                                         /*!< I3CS_T::DEVADDR: SA Position */
#define I3CS_DEVADDR_SA_Msk        (0x7FUL << I3CS_DEVADDR_SA_Pos)              /*!< I3CS_T::DEVADDR: SA Mask */

#define I3CS_DEVADDR_SAVALID_Pos   (15U)                                        /*!< I3CS_T::DEVADDR: SAVALID Position */
#define I3CS_DEVADDR_SAVALID_Msk   (0x1UL << I3CS_DEVADDR_SAVALID_Pos)          /*!< I3CS_T::DEVADDR: SAVALID Mask */

#define I3CS_DEVADDR_DA_Pos        (16U)                                        /*!< I3CS_T::DEVADDR: DA Position */
#define I3CS_DEVADDR_DA_Msk        (0x7FUL << I3CS_DEVADDR_DA_Pos)              /*!< I3CS_T::DEVADDR: DA Mask */

#define I3CS_DEVADDR_DAVALID_Pos   (31U)                                        /*!< I3CS_T::DEVADDR: DAVALID Position */
#define I3CS_DEVADDR_DAVALID_Msk   (0x1UL << I3CS_DEVADDR_DAVALID_Pos)          /*!< I3CS_T::DEVADDR: DAVALID Mask */

/* CMD / RESP / DATA --------------------------------------------------------*/
#define I3CS_RESPQUE_RESPQUE_Pos   (0U)                                         /*!< I3CS_T::RESPQUE: RESPQUE Position */
#define I3CS_RESPQUE_RESPQUE_Msk   (0xFFFFFFFFUL << I3CS_RESPQUE_RESPQUE_Pos)   /*!< I3CS_T::RESPQUE: RESPQUE Mask */

#define I3CS_TXRXDAT_DAT_Pos       (0U)                                         /*!< I3CS_T::TXRXDAT: DAT Position */
#define I3CS_TXRXDAT_DAT_Msk       (0xFFFFFFFFUL << I3CS_TXRXDAT_DAT_Pos)       /*!< I3CS_T::TXRXDAT: DAT Mask */

/* QUE / DB THRESHOLD -------------------------------------------------------*/
#define I3CS_QUETHCTL_RESPTH_Pos   (8U)                                         /*!< I3CS_T::QUETHCTL: RESPTH Position */
#define I3CS_QUETHCTL_RESPTH_Msk   (0xFFUL << I3CS_QUETHCTL_RESPTH_Pos)         /*!< I3CS_T::QUETHCTL: RESPTH Mask */

#define I3CS_DBTHCTL_RXTH_Pos      (8U)                                         /*!< I3CS_T::DBTHCTL: RXTH Position */
#define I3CS_DBTHCTL_RXTH_Msk      (0x7UL << I3CS_DBTHCTL_RXTH_Pos)             /*!< I3CS_T::DBTHCTL: RXTH Mask */

#define I3CS_DBTHCTL_RXSTATH_Pos   (24U)                                        /*!< I3CS_T::DBTHCTL: RXSTATH Position */
#define I3CS_DBTHCTL_RXSTATH_Msk   (0x7UL << I3CS_DBTHCTL_RXSTATH_Pos)          /*!< I3CS_T::DBTHCTL: RXSTATH Mask */

/* RESET CONTROL ------------------------------------------------------------*/
#define I3CS_RSTCTL_SWRST_Pos      (0U)                                         /*!< I3CS_T::RSTCTL: SWRST Position */
#define I3CS_RSTCTL_SWRST_Msk      (0x1UL << I3CS_RSTCTL_SWRST_Pos)             /*!< I3CS_T::RSTCTL: SWRST Mask */

#define I3CS_RSTCTL_RESPRST_Pos    (2U)                                         /*!< I3CS_T::RSTCTL: RESPRST Position */
#define I3CS_RSTCTL_RESPRST_Msk    (0x1UL << I3CS_RSTCTL_RESPRST_Pos)           /*!< I3CS_T::RSTCTL: RESPRST Mask */

#define I3CS_RSTCTL_RXRST_Pos      (4U)                                         /*!< I3CS_T::RSTCTL: RXRST Position */
#define I3CS_RSTCTL_RXRST_Msk      (0x1UL << I3CS_RSTCTL_RXRST_Pos)             /*!< I3CS_T::RSTCTL: RXRST Mask */

/* SLVEVNTS -----------------------------------------------------------------*/
#define I3CS_SLVEVNTS_SIREN_Pos    (0U)                                         /*!< I3CS_T::SLVEVNTS: SIREN Position */
#define I3CS_SLVEVNTS_SIREN_Msk    (0x1UL << I3CS_SLVEVNTS_SIREN_Pos)           /*!< I3CS_T::SLVEVNTS: SIREN Mask */

#define I3CS_SLVEVNTS_HJEN_Pos     (3U)                                         /*!< I3CS_T::SLVEVNTS: HJEN Position */
#define I3CS_SLVEVNTS_HJEN_Msk     (0x1UL << I3CS_SLVEVNTS_HJEN_Pos)            /*!< I3CS_T::SLVEVNTS: HJEN Mask */

#define I3CS_SLVEVNTS_ACTSTSTS_Pos (4U)                                         /*!< I3CS_T::SLVEVNTS: ACTSTSTS Position */
#define I3CS_SLVEVNTS_ACTSTSTS_Msk (0x3UL << I3CS_SLVEVNTS_ACTSTSTS_Pos)        /*!< I3CS_T::SLVEVNTS: ACTSTSTS Mask */

#define I3CS_SLVEVNTS_MRLUPD_Pos   (6U)                                         /*!< I3CS_T::SLVEVNTS: MRLUPD Position */
#define I3CS_SLVEVNTS_MRLUPD_Msk   (0x1UL << I3CS_SLVEVNTS_MRLUPD_Pos)          /*!< I3CS_T::SLVEVNTS: MRLUPD Mask */

#define I3CS_SLVEVNTS_MWLUPD_Pos   (7U)                                         /*!< I3CS_T::SLVEVNTS: MWLUPD Position */
#define I3CS_SLVEVNTS_MWLUPD_Msk   (0x1UL << I3CS_SLVEVNTS_MWLUPD_Pos)          /*!< I3CS_T::SLVEVNTS: MWLUPD Mask */

/* INTSTS -------------------------------------------------------------------*/
#define I3CS_INTSTS_RXTH_Pos       (1U)                                         /*!< I3CS_T::INTSTS: RXTH Position */
#define I3CS_INTSTS_RXTH_Msk       (0x1UL << I3CS_INTSTS_RXTH_Pos)              /*!< I3CS_T::INTSTS: RXTH Mask */

#define I3CS_INTSTS_RESPRDY_Pos    (4U)                                         /*!< I3CS_T::INTSTS: RESPRDY Position */
#define I3CS_INTSTS_RESPRDY_Msk    (0x1UL << I3CS_INTSTS_RESPRDY_Pos)           /*!< I3CS_T::INTSTS: RESPRDY Mask */

#define I3CS_INTSTS_CCCUPD_Pos     (6U)                                         /*!< I3CS_T::INTSTS: CCCUPD Position */
#define I3CS_INTSTS_CCCUPD_Msk     (0x1UL << I3CS_INTSTS_CCCUPD_Pos)            /*!< I3CS_T::INTSTS: CCCUPD Mask */

#define I3CS_INTSTS_DAA_Pos        (8U)                                         /*!< I3CS_T::INTSTS: DAA Position */
#define I3CS_INTSTS_DAA_Msk        (0x1UL << I3CS_INTSTS_DAA_Pos)               /*!< I3CS_T::INTSTS: DAA Mask */

#define I3CS_INTSTS_TFRERR_Pos     (9U)                                         /*!< I3CS_T::INTSTS: TFRERR Position */
#define I3CS_INTSTS_TFRERR_Msk     (0x1UL << I3CS_INTSTS_TFRERR_Pos)            /*!< I3CS_T::INTSTS: TFRERR Mask */

#define I3CS_INTSTS_READREQ_Pos    (11U)                                        /*!< I3CS_T::INTSTS: READREQ Position */
#define I3CS_INTSTS_READREQ_Msk    (0x1UL << I3CS_INTSTS_READREQ_Pos)           /*!< I3CS_T::INTSTS: READREQ Mask */

#define I3CS_INTSTS_IBIUPD_Pos     (12U)                                        /*!< I3CS_T::INTSTS: IBIUPD Position */
#define I3CS_INTSTS_IBIUPD_Msk     (0x1UL << I3CS_INTSTS_IBIUPD_Pos)            /*!< I3CS_T::INTSTS: IBIUPD Mask */

#define I3CS_INTSTS_STADET_Pos     (16U)                                        /*!< I3CS_T::INTSTS: STADET Position */
#define I3CS_INTSTS_STADET_Msk     (0x1UL << I3CS_INTSTS_STADET_Pos)            /*!< I3CS_T::INTSTS: STADET Mask */

#define I3CS_INTSTS_RSTPTDET_Pos   (17U)                                        /*!< I3CS_T::INTSTS: RSTPTDET Position */
#define I3CS_INTSTS_RSTPTDET_Msk   (0x1UL << I3CS_INTSTS_RSTPTDET_Pos)          /*!< I3CS_T::INTSTS: RSTPTDET Mask */

#define I3CS_INTSTS_GRPADDRA_Pos   (18U)                                        /*!< I3CS_T::INTSTS: GRPADDRA Position */
#define I3CS_INTSTS_GRPADDRA_Msk   (0x1UL << I3CS_INTSTS_GRPADDRA_Pos)          /*!< I3CS_T::INTSTS: GRPADDRA Mask */

#define I3CS_INTSTS_SDARES_Pos     (19U)                                        /*!< I3CS_T::INTSTS: SDARES Position */
#define I3CS_INTSTS_SDARES_Msk     (0x1UL << I3CS_INTSTS_SDARES_Pos)            /*!< I3CS_T::INTSTS: SDARES Mask */

#define I3CS_INTSTS_EXTFINS_Pos    (20U)                                        /*!< I3CS_T::INTSTS: EXTFINS Position */
#define I3CS_INTSTS_EXTFINS_Msk    (0x1UL << I3CS_INTSTS_EXTFINS_Pos)           /*!< I3CS_T::INTSTS: EXTFINS Mask */

#define I3CS_INTSTS_EXTTXTH_Pos    (21U)                                        /*!< I3CS_T::INTSTS: EXTTXTH Position */
#define I3CS_INTSTS_EXTTXTH_Msk    (0x1UL << I3CS_INTSTS_EXTTXTH_Pos)           /*!< I3CS_T::INTSTS: EXTTXTH Mask */

/* INTSTSEN -----------------------------------------------------------------*/
#define I3CS_INTSTSEN_RXTH_Pos     (1U)                                         /*!< I3CS_T::INTSTSEN: RXTH Position */
#define I3CS_INTSTSEN_RXTH_Msk     (0x1UL << I3CS_INTSTSEN_RXTH_Pos)            /*!< I3CS_T::INTSTSEN: RXTH Mask */

#define I3CS_INTSTSEN_RESPRDY_Pos  (4U)                                         /*!< I3CS_T::INTSTSEN: RESPRDY Position */
#define I3CS_INTSTSEN_RESPRDY_Msk  (0x1UL << I3CS_INTSTSEN_RESPRDY_Pos)         /*!< I3CS_T::INTSTSEN: RESPRDY Mask */

#define I3CS_INTSTSEN_CCCUPD_Pos   (6U)                                         /*!< I3CS_T::INTSTSEN: CCCUPD Position */
#define I3CS_INTSTSEN_CCCUPD_Msk   (0x1UL << I3CS_INTSTSEN_CCCUPD_Pos)          /*!< I3CS_T::INTSTSEN: CCCUPD Mask */

#define I3CS_INTSTSEN_DAA_Pos      (8U)                                         /*!< I3CS_T::INTSTSEN: DAA Position */
#define I3CS_INTSTSEN_DAA_Msk      (0x1UL << I3CS_INTSTSEN_DAA_Pos)             /*!< I3CS_T::INTSTSEN: DAA Mask */

#define I3CS_INTSTSEN_TFRERR_Pos   (9U)                                         /*!< I3CS_T::INTSTSEN: TFRERR Position */
#define I3CS_INTSTSEN_TFRERR_Msk   (0x1UL << I3CS_INTSTSEN_TFRERR_Pos)          /*!< I3CS_T::INTSTSEN: TFRERR Mask */

#define I3CS_INTSTSEN_READREQ_Pos  (11U)                                        /*!< I3CS_T::INTSTSEN: READREQ Position */
#define I3CS_INTSTSEN_READREQ_Msk  (0x1UL << I3CS_INTSTSEN_READREQ_Pos)         /*!< I3CS_T::INTSTSEN: READREQ Mask */

#define I3CS_INTSTSEN_IBIUPD_Pos   (12U)                                        /*!< I3CS_T::INTSTSEN: IBIUPD Position */
#define I3CS_INTSTSEN_IBIUPD_Msk   (0x1UL << I3CS_INTSTSEN_IBIUPD_Pos)          /*!< I3CS_T::INTSTSEN: IBIUPD Mask */

#define I3CS_INTSTSEN_STADET_Pos   (16U)                                        /*!< I3CS_T::INTSTSEN: STADET Position */
#define I3CS_INTSTSEN_STADET_Msk   (0x1UL << I3CS_INTSTSEN_STADET_Pos)          /*!< I3CS_T::INTSTSEN: STADET Mask */

#define I3CS_INTSTSEN_RSTPTDET_Pos (17U)                                        /*!< I3CS_T::INTSTSEN: RSTPTDET Position */
#define I3CS_INTSTSEN_RSTPTDET_Msk (0x1UL << I3CS_INTSTSEN_RSTPTDET_Pos)        /*!< I3CS_T::INTSTSEN: RSTPTDET Mask */

#define I3CS_INTSTSEN_GRPADDRA_Pos (18U)                                        /*!< I3CS_T::INTSTSEN: GRPADDRA Position */
#define I3CS_INTSTSEN_GRPADDRA_Msk (0x1UL << I3CS_INTSTSEN_GRPADDRA_Pos)        /*!< I3CS_T::INTSTSEN: GRPADDRA Mask */

#define I3CS_INTSTSEN_SDARES_Pos   (19U)                                        /*!< I3CS_T::INTSTSEN: SDARES Position */
#define I3CS_INTSTSEN_SDARES_Msk   (0x1UL << I3CS_INTSTSEN_SDARES_Pos)          /*!< I3CS_T::INTSTSEN: SDARES Mask */

#define I3CS_INTSTSEN_EXTFINS_Pos  (20U)                                        /*!< I3CS_T::INTSTSEN: EXTFINS Position */
#define I3CS_INTSTSEN_EXTFINS_Msk  (0x1UL << I3CS_INTSTSEN_EXTFINS_Pos)         /*!< I3CS_T::INTSTSEN: EXTFINS Mask */

#define I3CS_INTSTSEN_EXTTXTH_Pos  (21U)                                        /*!< I3CS_T::INTSTSEN: EXTTXTH Position */
#define I3CS_INTSTSEN_EXTTXTH_Msk  (0x1UL << I3CS_INTSTSEN_EXTTXTH_Pos)         /*!< I3CS_T::INTSTSEN: EXTTXTH Mask */

/* INTEN --------------------------------------------------------------------*/
#define I3CS_INTEN_RXTH_Pos        (1U)                                         /*!< I3CS_T::INTEN: RXTH Position */
#define I3CS_INTEN_RXTH_Msk        (0x1UL << I3CS_INTEN_RXTH_Pos)               /*!< I3CS_T::INTEN: RXTH Mask */

#define I3CS_INTEN_RESPRDY_Pos     (4U)                                         /*!< I3CS_T::INTEN: RESPRDY Position */
#define I3CS_INTEN_RESPRDY_Msk     (0x1UL << I3CS_INTEN_RESPRDY_Pos)            /*!< I3CS_T::INTEN: RESPRDY Mask */

#define I3CS_INTEN_CCCUPD_Pos      (6U)                                         /*!< I3CS_T::INTEN: CCCUPD Position */
#define I3CS_INTEN_CCCUPD_Msk      (0x1UL << I3CS_INTEN_CCCUPD_Pos)             /*!< I3CS_T::INTEN: CCCUPD Mask */

#define I3CS_INTEN_DAA_Pos         (8U)                                         /*!< I3CS_T::INTEN: DAA Position */
#define I3CS_INTEN_DAA_Msk         (0x1UL << I3CS_INTEN_DAA_Pos)                /*!< I3CS_T::INTEN: DAA Mask */

#define I3CS_INTEN_TFRERR_Pos      (9U)                                         /*!< I3CS_T::INTEN: TFRERR Position */
#define I3CS_INTEN_TFRERR_Msk      (0x1UL << I3CS_INTEN_TFRERR_Pos)             /*!< I3CS_T::INTEN: TFRERR Mask */

#define I3CS_INTEN_READREQ_Pos     (11U)                                        /*!< I3CS_T::INTEN: READREQ Position */
#define I3CS_INTEN_READREQ_Msk     (0x1UL << I3CS_INTEN_READREQ_Pos)            /*!< I3CS_T::INTEN: READREQ Mask */

#define I3CS_INTEN_IBIUPD_Pos      (12U)                                        /*!< I3CS_T::INTEN: IBIUPD Position */
#define I3CS_INTEN_IBIUPD_Msk      (0x1UL << I3CS_INTEN_IBIUPD_Pos)             /*!< I3CS_T::INTEN: IBIUPD Mask */

#define I3CS_INTEN_STADET_Pos      (16U)                                        /*!< I3CS_T::INTEN: STADET Position */
#define I3CS_INTEN_STADET_Msk      (0x1UL << I3CS_INTEN_STADET_Pos)             /*!< I3CS_T::INTEN: STADET Mask */

#define I3CS_INTEN_RSTPTDET_Pos    (17U)                                        /*!< I3CS_T::INTEN: RSTPTDET Position */
#define I3CS_INTEN_RSTPTDET_Msk    (0x1UL << I3CS_INTEN_RSTPTDET_Pos)           /*!< I3CS_T::INTEN: RSTPTDET Mask */

#define I3CS_INTEN_GRPADDRA_Pos    (18U)                                        /*!< I3CS_T::INTEN: GRPADDRA Position */
#define I3CS_INTEN_GRPADDRA_Msk    (0x1UL << I3CS_INTEN_GRPADDRA_Pos)           /*!< I3CS_T::INTEN: GRPADDRA Mask */

#define I3CS_INTEN_SDARES_Pos      (19U)                                        /*!< I3CS_T::INTEN: SDARES Position */
#define I3CS_INTEN_SDARES_Msk      (0x1UL << I3CS_INTEN_SDARES_Pos)             /*!< I3CS_T::INTEN: SDARES Mask */

#define I3CS_INTEN_EXTFINS_Pos     (20U)                                        /*!< I3CS_T::INTEN: EXTFINS Position */
#define I3CS_INTEN_EXTFINS_Msk     (0x1UL << I3CS_INTEN_EXTFINS_Pos)            /*!< I3CS_T::INTEN: EXTFINS Mask */

#define I3CS_INTEN_EXTTXTH_Pos     (21U)                                        /*!< I3CS_T::INTEN: EXTTXTH Position */
#define I3CS_INTEN_EXTTXTH_Msk     (0x1UL << I3CS_INTEN_EXTTXTH_Pos)            /*!< I3CS_T::INTEN: EXTTXTH Mask */

/* QUESTSLV -----------------------------------------------------------------*/
#define I3CS_QUESTSLV_RESPLV_Pos   (8U)                                         /*!< I3CS_T::QUESTSLV: RESPLV Position */
#define I3CS_QUESTSLV_RESPLV_Msk   (0xFFUL << I3CS_QUESTSLV_RESPLV_Pos)         /*!< I3CS_T::QUESTSLV: RESPLV Mask     */

/* DBSTSLV ------------------------------------------------------------------*/
#define I3CS_DBSTSLV_TXELV_Pos     (0U)                                         /*!< I3CS_T::DBSTSLV: TXELV Position */
#define I3CS_DBSTSLV_TXELV_Msk     (0xFFUL << I3CS_DBSTSLV_TXELV_Pos)           /*!< I3CS_T::DBSTSLV: TXELV Mask     */

#define I3CS_DBSTSLV_RXLV_Pos      (16U)                                        /*!< I3CS_T::DBSTSLV: RXLV Position */
#define I3CS_DBSTSLV_RXLV_Msk      (0xFFUL << I3CS_DBSTSLV_RXLV_Pos)            /*!< I3CS_T::DBSTSLV: RXLV Mask     */

/* PRESENTS -----------------------------------------------------------------*/
#define I3CS_PRESENTS_TFRTYPE_Pos  (8U)                                         /*!< I3CS_T::PRESENTS: TFRTYPE Position */
#define I3CS_PRESENTS_TFRTYPE_Msk  (0x3FUL << I3CS_PRESENTS_TFRTYPE_Pos)        /*!< I3CS_T::PRESENTS: TFRTYPE Mask     */

#define I3CS_PRESENTS_TID_Pos      (24U)                                        /*!< I3CS_T::PRESENTS: TID Position */
#define I3CS_PRESENTS_TID_Msk      (0xFUL << I3CS_PRESENTS_TID_Pos)             /*!< I3CS_T::PRESENTS: TID Mask     */

/* CCCDEVS ------------------------------------------------------------------*/
#define I3CS_CCCDEVS_PENDINT_Pos   (0U)                                         /*!< I3CS_T::CCCDEVS: PENDINT Position */
#define I3CS_CCCDEVS_PENDINT_Msk   (0xFUL << I3CS_CCCDEVS_PENDINT_Pos)          /*!< I3CS_T::CCCDEVS: PENDINT Mask     */

#define I3CS_CCCDEVS_PROTERR_Pos   (5U)                                         /*!< I3CS_T::CCCDEVS: PROTERR Position */
#define I3CS_CCCDEVS_PROTERR_Msk   (0x1UL << I3CS_CCCDEVS_PROTERR_Pos)          /*!< I3CS_T::CCCDEVS: PROTERR Mask     */

#define I3CS_CCCDEVS_ACTMODE_Pos   (6U)                                         /*!< I3CS_T::CCCDEVS: ACTMODE Position */
#define I3CS_CCCDEVS_ACTMODE_Msk   (0x3UL << I3CS_CCCDEVS_ACTMODE_Pos)          /*!< I3CS_T::CCCDEVS: ACTMODE Mask     */

#define I3CS_CCCDEVS_UDFERR_Pos    (8U)                                         /*!< I3CS_T::CCCDEVS: UDFERR Position */
#define I3CS_CCCDEVS_UDFERR_Msk    (0x1UL << I3CS_CCCDEVS_UDFERR_Pos)           /*!< I3CS_T::CCCDEVS: UDFERR Mask     */

#define I3CS_CCCDEVS_SLVBUSY_Pos   (9U)                                         /*!< I3CS_T::CCCDEVS: SLVBUSY Position */
#define I3CS_CCCDEVS_SLVBUSY_Msk   (0x1UL << I3CS_CCCDEVS_SLVBUSY_Pos)          /*!< I3CS_T::CCCDEVS: SLVBUSY Mask     */

#define I3CS_CCCDEVS_OVFERR_Pos    (10U)                                        /*!< I3CS_T::CCCDEVS: OVFERR Position */
#define I3CS_CCCDEVS_OVFERR_Msk    (0x1UL << I3CS_CCCDEVS_OVFERR_Pos)           /*!< I3CS_T::CCCDEVS: OVFERR Mask     */

#define I3CS_CCCDEVS_DATNRDY_Pos   (11U)                                        /*!< I3CS_T::CCCDEVS: DATNRDY Position */
#define I3CS_CCCDEVS_DATNRDY_Msk   (0x1UL << I3CS_CCCDEVS_DATNRDY_Pos)          /*!< I3CS_T::CCCDEVS: DATNRDY Mask     */

#define I3CS_CCCDEVS_BFNAVAIL_Pos  (12U)                                        /*!< I3CS_T::CCCDEVS: BFNAVAIL Position */
#define I3CS_CCCDEVS_BFNAVAIL_Msk  (0x1UL << I3CS_CCCDEVS_BFNAVAIL_Pos)         /*!< I3CS_T::CCCDEVS: BFNAVAIL Mask     */

#define I3CS_CCCDEVS_FRAMEERR_Pos  (13U)                                        /*!< I3CS_T::CCCDEVS: FRAMEERR Position */
#define I3CS_CCCDEVS_FRAMEERR_Msk  (0x1UL << I3CS_CCCDEVS_FRAMEERR_Pos)         /*!< I3CS_T::CCCDEVS: FRAMEERR Mask     */

#define I3CS_CCCDEVS_PECERR_Pos    (15U)                                        /*!< I3CS_T::CCCDEVS: PECERR Position */
#define I3CS_CCCDEVS_PECERR_Msk    (0x1UL << I3CS_CCCDEVS_PECERR_Pos)           /*!< I3CS_T::CCCDEVS: PECERR Mask     */

/* SLVMID -------------------------------------------------------------------*/
#define I3CS_SLVMID_PIDTYPE_Pos    (0U)                                         /*!< I3CS_T::SLVMID: PIDTYPE Position */
#define I3CS_SLVMID_PIDTYPE_Msk    (0x1UL << I3CS_SLVMID_PIDTYPE_Pos)           /*!< I3CS_T::SLVMID: PIDTYPE Mask     */

#define I3CS_SLVMID_MID_Pos        (1U)                                         /*!< I3CS_T::SLVMID: MID Position */
#define I3CS_SLVMID_MID_Msk        (0x7FFFUL << I3CS_SLVMID_MID_Pos)            /*!< I3CS_T::SLVMID: MID Mask     */

/* SLVPID -------------------------------------------------------------------*/
#define I3CS_SLVPID_ADDLMEAN_Pos   (0U)                                         /*!< I3CS_T::SLVPID: ADDLMEAN Position */
#define I3CS_SLVPID_ADDLMEAN_Msk   (0xFFFUL << I3CS_SLVPID_ADDLMEAN_Pos)        /*!< I3CS_T::SLVPID: ADDLMEAN Mask     */

#define I3CS_SVLPID_INSTID_Pos     (12U)                                        /*!< I3CS_T::SLVPID: INSTID Position */
#define I3CS_SVLPID_INSTID_Msk     (0xFUL << I3CS_SVLPID_INSTID_Pos)            /*!< I3CS_T::SLVPID: INSTID Mask     */

#define I3CS_SLVPID_PARTID_Pos     (16U)                                        /*!< I3CS_T::SLVPID: PARTID Position */
#define I3CS_SLVPID_PARTID_Msk     (0xFFFFUL << I3CS_SLVPID_PARTID_Pos)         /*!< I3CS_T::SLVPID: PARTID Mask     */

/* SLVCHAR ------------------------------------------------------------------*/
#define I3CS_SLVCHAR_MXDSLIMT_Pos  (0U)                                         /*!< I3CS_T::SLVCHAR: MXDSLIMT Position */
#define I3CS_SLVCHAR_MXDSLIMT_Msk  (0x1UL << I3CS_SLVCHAR_MXDSLIMT_Pos)         /*!< I3CS_T::SLVCHAR: MXDSLIMT Mask     */

#define I3CS_SLVCHAR_IBICAP_Pos    (1U)                                         /*!< I3CS_T::SLVCHAR: IBICAP Position */
#define I3CS_SLVCHAR_IBICAP_Msk    (0x1UL << I3CS_SLVCHAR_IBICAP_Pos)           /*!< I3CS_T::SLVCHAR: IBICAP Mask     */

#define I3CS_SLVCHAR_IBIPL_Pos     (2U)                                         /*!< I3CS_T::SLVCHAR: IBIPL Position */
#define I3CS_SLVCHAR_IBIPL_Msk     (0x1UL << I3CS_SLVCHAR_IBIPL_Pos)            /*!< I3CS_T::SLVCHAR: IBIPL Mask     */

#define I3CS_SLVCHAR_OLINECAP_Pos  (3U)                                         /*!< I3CS_T::SLVCHAR: OLINECAP Position */
#define I3CS_SLVCHAR_OLINECAP_Msk  (0x1UL << I3CS_SLVCHAR_OLINECAP_Pos)         /*!< I3CS_T::SLVCHAR: OLINECAP Mask     */

#define I3CS_SLVCHAR_BRIDGEID_Pos  (4U)                                         /*!< I3CS_T::SLVCHAR: BRIDGEID Position */
#define I3CS_SLVCHAR_BRIDGEID_Msk  (0x1UL << I3CS_SLVCHAR_BRIDGEID_Pos)         /*!< I3CS_T::SLVCHAR: BRIDGEID Mask     */

#define I3CS_SLVCHAR_HDRCAP_Pos    (5U)                                         /*!< I3CS_T::SLVCHAR: HDRCAP Position */
#define I3CS_SLVCHAR_HDRCAP_Msk    (0x1UL << I3CS_SLVCHAR_HDRCAP_Pos)           /*!< I3CS_T::SLVCHAR: HDRCAP Mask     */

#define I3CS_SLVCHAR_DEVROLE_Pos   (6U)                                         /*!< I3CS_T::SLVCHAR: DEVROLE Position */
#define I3CS_SLVCHAR_DEVROLE_Msk   (0x3UL << I3CS_SLVCHAR_DEVROLE_Pos)          /*!< I3CS_T::SLVCHAR: DEVROLE Mask     */

#define I3CS_SLVCHAR_DCR_Pos       (8U)                                         /*!< I3CS_T::SLVCHAR: DCR Position */
#define I3CS_SLVCHAR_DCR_Msk       (0xFFUL << I3CS_SLVCHAR_DCR_Pos)             /*!< I3CS_T::SLVCHAR: DCR Mask     */

#define I3CS_SLVCHAR_HDRCAPV_Pos   (16U)                                        /*!< I3CS_T::SLVCHAR: HDRCAPV Position */
#define I3CS_SLVCHAR_HDRCAPV_Msk   (0xFFUL << I3CS_SLVCHAR_HDRCAPV_Pos)         /*!< I3CS_T::SLVCHAR: HDRCAPV Mask     */

/* SLVMXLEN -----------------------------------------------------------------*/
#define I3CS_SLVMXLEN_MWL_Pos      (0U)                                         /*!< I3CS_T::SLVMXLEN: MWL Position */
#define I3CS_SLVMXLEN_MWL_Msk      (0xFFFFUL << I3CS_SLVMXLEN_MWL_Pos)          /*!< I3CS_T::SLVMXLEN: MWL Mask     */

#define I3CS_SLVMXLEN_MRL_Pos      (16U)                                        /*!< I3CS_T::SLVMXLEN: MRL Position */
#define I3CS_SLVMXLEN_MRL_Msk      (0xFFFFUL << I3CS_SLVMXLEN_MRL_Pos)          /*!< I3CS_T::SLVMXLEN: MRL Mask     */

/* MXDS ---------------------------------------------------------------------*/
#define I3CS_MXDS_MXWR_Pos         (0U)                                         /*!< I3CS_T::MXDS: MXWR Position */
#define I3CS_MXDS_MXWR_Msk         (0x7UL << I3CS_MXDS_MXWR_Pos)                /*!< I3CS_T::MXDS: MXWR Mask     */

#define I3CS_MXDS_DEFBYTE_Pos      (3U)                                         /*!< I3CS_T::MXDS: DEFBYTE Position */
#define I3CS_MXDS_DEFBYTE_Msk      (0x1UL << I3CS_MXDS_DEFBYTE_Pos)             /*!< I3CS_T::MXDS: DEFBYTE Mask     */

#define I3CS_MXDS_MXRD_Pos         (8U)                                         /*!< I3CS_T::MXDS: MXRD Position */
#define I3CS_MXDS_MXRD_Msk         (0x7UL << I3CS_MXDS_MXRD_Pos)                /*!< I3CS_T::MXDS: MXRD Mask     */

#define I3CS_MXDS_STPPERM_Pos      (19U)                                        /*!< I3CS_T::MXDS: STPPERM Position */
#define I3CS_MXDS_STPPERM_Msk      (0x1UL << I3CS_MXDS_STPPERM_Pos)             /*!< I3CS_T::MXDS: STPPERM Mask     */

/* SIR ----------------------------------------------------------------------*/
#define I3CS_SIR_EN_Pos            (0U)                                         /*!< I3CS_T::SIR: EN Position */
#define I3CS_SIR_EN_Msk            (0x1UL << I3CS_SIR_EN_Pos)                   /*!< I3CS_T::SIR: EN Mask     */

#define I3CS_SIR_CTL_Pos           (1U)                                         /*!< I3CS_T::SIR: CTL Position */
#define I3CS_SIR_CTL_Msk           (0x3UL << I3CS_SIR_CTL_Pos)                  /*!< I3CS_T::SIR: CTL Mask     */

#define I3CS_SIR_TS_Pos            (4U)                                         /*!< I3CS_T::SIR: TS Position */
#define I3CS_SIR_TS_Msk            (0x1UL << I3CS_SIR_TS_Pos)                   /*!< I3CS_T::SIR: TS Mask     */

#define I3CS_SIR_MDB_Pos           (8U)                                         /*!< I3CS_T::SIR: MDB Position */
#define I3CS_SIR_MDB_Msk           (0xFFUL << I3CS_SIR_MDB_Pos)                 /*!< I3CS_T::SIR: MDB Mask     */

#define I3CS_SIR_DATLEN_Pos        (16U)                                        /*!< I3CS_T::SIR: DATLEN Position */
#define I3CS_SIR_DATLEN_Msk        (0xFFUL << I3CS_SIR_DATLEN_Pos)              /*!< I3CS_T::SIR: DATLEN Mask     */

#define I3CS_SIR_TGTIDX_Pos        (28U)                                        /*!< I3CS_T::SIR: TGTIDX Position */
#define I3CS_SIR_TGTIDX_Msk        (0xFUL << I3CS_SIR_TGTIDX_Pos)               /*!< I3CS_T::SIR: TGTIDX Mask     */

/* SIRDAT -------------------------------------------------------------------*/
#define I3CS_SIRDAT_DAT0_Pos       (0U)                                         /*!< I3CS_T::SIRDAT: DAT0 Position */
#define I3CS_SIRDAT_DAT0_Msk       (0xFFUL << I3CS_SIRDAT_DAT0_Pos)             /*!< I3CS_T::SIRDAT: DAT0 Mask     */

#define I3CS_SIRDAT_DAT1_Pos       (8U)                                         /*!< I3CS_T::SIRDAT: DAT1 Position */
#define I3CS_SIRDAT_DAT1_Msk       (0xFFUL << I3CS_SIRDAT_DAT1_Pos)             /*!< I3CS_T::SIRDAT: DAT1 Mask     */

#define I3CS_SIRDAT_DAT2_Pos       (16U)                                        /*!< I3CS_T::SIRDAT: DAT2 Position */
#define I3CS_SIRDAT_DAT2_Msk       (0xFFUL << I3CS_SIRDAT_DAT2_Pos)             /*!< I3CS_T::SIRDAT: DAT2 Mask     */

#define I3CS_SIRDAT_DAT3_Pos       (24U)                                        /*!< I3CS_T::SIRDAT: DAT3 Position */
#define I3CS_SIRDAT_DAT3_Msk       (0xFFUL << I3CS_SIRDAT_DAT3_Pos)             /*!< I3CS_T::SIRDAT: DAT3 Mask     */

/* SIRRESP ------------------------------------------------------------------*/
#define I3CS_SIRRESP_IBISTS_Pos    (0U)                                         /*!< I3CS_T::SIRRESP: IBISTS Position */
#define I3CS_SIRRESP_IBISTS_Msk    (0x7UL << I3CS_SIRRESP_IBISTS_Pos)           /*!< I3CS_T::SIRRESP: IBISTS Mask     */

#define I3CS_SIRRESP_DATLEN_Pos    (8U)                                         /*!< I3CS_T::SIRRESP: DATLEN Position */
#define I3CS_SIRRESP_DATLEN_Msk    (0xFFFFUL << I3CS_SIRRESP_DATLEN_Pos)        /*!< I3CS_T::SIRRESP: DATLEN Mask     */

/* INSTSTS ------------------------------------------------------------------*/
#define I3CS_INSTSTS_INTERSTS_Pos  (0U)                                         /*!< I3CS_T::INSTSTS: INTERSTS Position */
#define I3CS_INSTSTS_INTERSTS_Msk  (0x3FUL << I3CS_INSTSTS_INTERSTS_Pos)        /*!< I3CS_T::INSTSTS: INTERSTS Mask     */

#define I3CS_INSTSTS_CCCING_Pos    (6U)                                         /*!< I3CS_T::INSTSTS: CCCING Position */
#define I3CS_INSTSTS_CCCING_Msk    (0x1UL << I3CS_INSTSTS_CCCING_Pos)           /*!< I3CS_T::INSTSTS: CCCING Mask     */

#define I3CS_INSTSTS_WRING_Pos     (7U)                                         /*!< I3CS_T::INSTSTS: WRING Position */
#define I3CS_INSTSTS_WRING_Msk     (0x1UL << I3CS_INSTSTS_WRING_Pos)            /*!< I3CS_T::INSTSTS: WRING Mask     */

#define I3CS_INSTSTS_WAKEUP_Pos    (8U)                                         /*!< I3CS_T::INSTSTS: WAKEUP Position */
#define I3CS_INSTSTS_WAKEUP_Msk    (0x1UL << I3CS_INSTSTS_WAKEUP_Pos)           /*!< I3CS_T::INSTSTS: WAKEUP Mask     */

/* BUSFAT -------------------------------------------------------------------*/
#define I3CS_BUSFAT_AVAILTC_Pos    (16U)                                        /*!< I3CS_T::BUSFAT: AVAILTC Position */
#define I3CS_BUSFAT_AVAILTC_Msk    (0xFFFFUL << I3CS_BUSFAT_AVAILTC_Pos)        /*!< I3CS_T::BUSFAT: AVAILTC Mask     */

/* BUSIDLET -----------------------------------------------------------------*/
#define I3CS_BUSIDLET_IDLETC_Pos   (0U)                                         /*!< I3CS_T::BUSIDLET: IDLETC Position */
#define I3CS_BUSIDLET_IDLETC_Msk   (0xFFFFFUL << I3CS_BUSIDLET_IDLETC_Pos)      /*!< I3CS_T::BUSIDLET: IDLETC Mask     */

/* RELSDA -------------------------------------------------------------------*/
#define I3CS_RELSDA_RELSDATC_Pos   (0U)                                         /*!< I3CS_T::RELSDA: RELSDATC Position */
#define I3CS_RELSDA_RELSDATC_Msk   (0xFFFFFUL << I3CS_RELSDA_RELSDATC_Pos)      /*!< I3CS_T::RELSDA: RELSDATC Mask     */

/* EXTDAT -------------------------------------------------------------------*/
#define I3CS_EXTDAT_EXTDAT_Pos     (0U)                                         /*!< I3CS_T::EXTDAT: EXTDAT Position */
#define I3CS_EXTDAT_EXTDAT_Msk     (0xFFFFFFFFUL << I3CS_EXTDAT_EXTDAT_Pos)     /*!< I3CS_T::EXTDAT: EXTDAT Mask     */

/* EXTTXTHS -----------------------------------------------------------------*/
#define I3CS_EXTTXTHS_ECMDTTS0_Pos (0U)                                         /*!< I3CS_T::EXTTXTHS: ECMDTTS0 Position */
#define I3CS_EXTTXTHS_ECMDTTS0_Msk (0x1UL << I3CS_EXTTXTHS_ECMDTTS0_Pos)        /*!< I3CS_T::EXTTXTHS: ECMDTTS0 Mask     */

#define I3CS_EXTTXTHS_ECMDTTS1_Pos (1U)                                         /*!< I3CS_T::EXTTXTHS: ECMDTTS1 Position */
#define I3CS_EXTTXTHS_ECMDTTS1_Msk (0x1UL << I3CS_EXTTXTHS_ECMDTTS1_Pos)        /*!< I3CS_T::EXTTXTHS: ECMDTTS1 Mask     */

#define I3CS_EXTTXTHS_ECMDTTS2_Pos (2U)                                         /*!< I3CS_T::EXTTXTHS: ECMDTTS2 Position */
#define I3CS_EXTTXTHS_ECMDTTS2_Msk (0x1UL << I3CS_EXTTXTHS_ECMDTTS2_Pos)        /*!< I3CS_T::EXTTXTHS: ECMDTTS2 Mask     */

#define I3CS_EXTTXTHS_ECMDTTS3_Pos (3U)                                         /*!< I3CS_T::EXTTXTHS: ECMDTTS3 Position */
#define I3CS_EXTTXTHS_ECMDTTS3_Msk (0x1UL << I3CS_EXTTXTHS_ECMDTTS3_Pos)        /*!< I3CS_T::EXTTXTHS: ECMDTTS3 Mask     */

/* EXTDBSL0 -----------------------------------------------------------------*/
#define I3CS_EXTDBSL0_TDBE0LVL_Pos (0U)                                         /*!< I3CS_T::EXTDBSL0: TDBE0LVL Position */
#define I3CS_EXTDBSL0_TDBE0LVL_Msk (0xFFUL << I3CS_EXTDBSL0_TDBE0LVL_Pos)       /*!< I3CS_T::EXTDBSL0: TDBE0LVL Mask     */

#define I3CS_EXTDBSL0_TDBE1LVL_Pos (16U)                                        /*!< I3CS_T::EXTDBSL0: TDBE1LVL Position */
#define I3CS_EXTDBSL0_TDBE1LVL_Msk (0xFFUL << I3CS_EXTDBSL0_TDBE1LVL_Pos)       /*!< I3CS_T::EXTDBSL0: TDBE1LVL Mask     */

/* EXTDBSL1 -----------------------------------------------------------------*/
#define I3CS_EXTDBSL1_TDBE2LVL_Pos (0U)                                         /*!< I3CS_T::EXTDBSL1: TDBE2LVL Position */
#define I3CS_EXTDBSL1_TDBE2LVL_Msk (0xFFUL << I3CS_EXTDBSL1_TDBE2LVL_Pos)       /*!< I3CS_T::EXTDBSL1: TDBE2LVL Mask     */

#define I3CS_EXTDBSL1_TDBE3LVL_Pos (16U)                                        /*!< I3CS_T::EXTDBSL1: TDBE3LVL Position */
#define I3CS_EXTDBSL1_TDBE3LVL_Msk (0xFFUL << I3CS_EXTDBSL1_TDBE3LVL_Pos)       /*!< I3CS_T::EXTDBSL1: TDBE3LVL Mask     */

/* EXTCMDW ------------------------------------------------------------------*/
#define I3CS_EXTCMDW1_CMDWORD1_Pos (0U)                                         /*!< I3CS_T::EXTCMDW1: CMDWORD1 Position */
#define I3CS_EXTCMDW1_CMDWORD1_Msk (0xFFFFFFFFUL << I3CS_EXTCMDW1_CMDWORD1_Pos) /*!< I3CS_T::EXTCMDW1: CMDWORD1 Mask     */

#define I3CS_EXTCMDW2_CMDWORD2_Pos (0U)                                         /*!< I3CS_T::EXTCMDW2: CMDWORD2 Position */
#define I3CS_EXTCMDW2_CMDWORD2_Msk (0xFFFFFFFFUL << I3CS_EXTCMDW2_CMDWORD2_Pos) /*!< I3CS_T::EXTCMDW2: CMDWORD2 Mask     */

/* EXTDBRST -----------------------------------------------------------------*/
#define I3CS_EXTDBRST_EXT0RST_Pos  (0U)                                         /*!< I3CS_T::EXTDBRST: EXT0RST Position */
#define I3CS_EXTDBRST_EXT0RST_Msk  (0x1UL << I3CS_EXTDBRST_EXT0RST_Pos)         /*!< I3CS_T::EXTDBRST: EXT0RST Mask     */

#define I3CS_EXTDBRST_EXT1RST_Pos  (1U)                                         /*!< I3CS_T::EXTDBRST: EXT1RST Position */
#define I3CS_EXTDBRST_EXT1RST_Msk  (0x1UL << I3CS_EXTDBRST_EXT1RST_Pos)         /*!< I3CS_T::EXTDBRST: EXT1RST Mask     */

#define I3CS_EXTDBRST_EXT2RST_Pos  (2U)                                         /*!< I3CS_T::EXTDBRST: EXT2RST Position */
#define I3CS_EXTDBRST_EXT2RST_Msk  (0x1UL << I3CS_EXTDBRST_EXT2RST_Pos)         /*!< I3CS_T::EXTDBRST: EXT2RST Mask     */

#define I3CS_EXTDBRST_EXT3RST_Pos  (3U)                                         /*!< I3CS_T::EXTDBRST: EXT3RST Position */
#define I3CS_EXTDBRST_EXT3RST_Msk  (0x1UL << I3CS_EXTDBRST_EXT3RST_Pos)         /*!< I3CS_T::EXTDBRST: EXT3RST Mask     */

/* EXTCMDFS -----------------------------------------------------------------*/
#define I3CS_EXTCMDFS_ECMD0FIN_Pos (0U)                                         /*!< I3CS_T::EXTCMDFS: ECMD0FIN Position */
#define I3CS_EXTCMDFS_ECMD0FIN_Msk (0x1UL << I3CS_EXTCMDFS_ECMD0FIN_Pos)        /*!< I3CS_T::EXTCMDFS: ECMD0FIN Mask     */

#define I3CS_EXTCMDFS_ECMD1FIN_Pos (1U)                                         /*!< I3CS_T::EXTCMDFS: ECMD1FIN Position */
#define I3CS_EXTCMDFS_ECMD1FIN_Msk (0x1UL << I3CS_EXTCMDFS_ECMD1FIN_Pos)        /*!< I3CS_T::EXTCMDFS: ECMD1FIN Mask     */

#define I3CS_EXTCMDFS_ECMD2FIN_Pos (2U)                                         /*!< I3CS_T::EXTCMDFS: ECMD2FIN Position */
#define I3CS_EXTCMDFS_ECMD2FIN_Msk (0x1UL << I3CS_EXTCMDFS_ECMD2FIN_Pos)        /*!< I3CS_T::EXTCMDFS: ECMD2FIN Mask     */

#define I3CS_EXTCMDFS_ECMD3FIN_Pos (3U)                                         /*!< I3CS_T::EXTCMDFS: ECMD3FIN Position */
#define I3CS_EXTCMDFS_ECMD3FIN_Msk (0x1UL << I3CS_EXTCMDFS_ECMD3FIN_Pos)        /*!< I3CS_T::EXTCMDFS: ECMD3FIN Mask     */

/* EXTTHLD ------------------------------------------------------------------*/
#define I3CS_EXTTHLD_RXRSPTH_Pos   (0U)                                         /*!< I3CS_T::EXTTHLD: RXRSPTH Position */
#define I3CS_EXTTHLD_RXRSPTH_Msk   (0x7UL << I3CS_EXTTHLD_RXRSPTH_Pos)          /*!< I3CS_T::EXTTHLD: RXRSPTH Mask     */

#define I3CS_EXTTHLD_TXEBTH_Pos    (16U)                                        /*!< I3CS_T::EXTTHLD: TXEBTH Position */
#define I3CS_EXTTHLD_TXEBTH_Msk    (0x7UL << I3CS_EXTTHLD_TXEBTH_Pos)           /*!< I3CS_T::EXTTHLD: TXEBTH Mask     */

/* GRPASTS ------------------------------------------------------------------*/
#define I3CS_GRPASTS_GRPADDR_Pos   (0U)                                         /*!< I3CS_T::GRPASTS: GRPADDR Position */
#define I3CS_GRPASTS_GRPADDR_Msk   (0x7FUL << I3CS_GRPASTS_GRPADDR_Pos)         /*!< I3CS_T::GRPASTS: GRPADDR Mask     */

#define I3CS_GRPASTS_GRPAVLD0_Pos  (8U)                                         /*!< I3CS_T::GRPASTS: GRPAVLD0 Position */
#define I3CS_GRPASTS_GRPAVLD0_Msk  (0x1UL << I3CS_GRPASTS_GRPAVLD0_Pos)         /*!< I3CS_T::GRPASTS: GRPAVLD0 Mask     */

#define I3CS_GRPASTS_GRPAVLD1_Pos  (9U)                                         /*!< I3CS_T::GRPASTS: GRPAVLD1 Position */
#define I3CS_GRPASTS_GRPAVLD1_Msk  (0x1UL << I3CS_GRPASTS_GRPAVLD1_Pos)         /*!< I3CS_T::GRPASTS: GRPAVLD1 Mask     */

#define I3CS_GRPASTS_GRPAVLD2_Pos  (10U)                                        /*!< I3CS_T::GRPASTS: GRPAVLD2 Position */
#define I3CS_GRPASTS_GRPAVLD2_Msk  (0x1UL << I3CS_GRPASTS_GRPAVLD2_Pos)         /*!< I3CS_T::GRPASTS: GRPAVLD2 Mask     */

/* VTGTADDR -----------------------------------------------------------------*/
#define I3CS_VTGTADDR_SADDR_Pos    (0U)                                         /*!< I3CS_T::VTGTADDR: SADDR Position */
#define I3CS_VTGTADDR_SADDR_Msk    (0x7FUL << I3CS_VTGTADDR_SADDR_Pos)          /*!< I3CS_T::VTGTADDR: SADDR Mask     */

#define I3CS_VTGTADDR_SAVALID_Pos  (7U)                                         /*!< I3CS_T::VTGTADDR: SAVALID Position */
#define I3CS_VTGTADDR_SAVALID_Msk  (0x1UL << I3CS_VTGTADDR_SAVALID_Pos)         /*!< I3CS_T::VTGTADDR: SAVALID Mask     */

#define I3CS_VTGTADDR_DADDR_Pos    (8U)                                         /*!< I3CS_T::VTGTADDR: DADDR Position */
#define I3CS_VTGTADDR_DADDR_Msk    (0x7FUL << I3CS_VTGTADDR_DADDR_Pos)          /*!< I3CS_T::VTGTADDR: DADDR Mask     */

#define I3CS_VTGTADDR_DAVALID_Pos  (15U)                                        /*!< I3CS_T::VTGTADDR: DAVALID Position */
#define I3CS_VTGTADDR_DAVALID_Msk  (0x1UL << I3CS_VTGTADDR_DAVALID_Pos)         /*!< I3CS_T::VTGTADDR: DAVALID Mask     */

#define I3CS_VTGTADDR_ENABLE_Pos   (31U)                                        /*!< I3CS_T::VTGTADDR: ENABLE Position */
#define I3CS_VTGTADDR_ENABLE_Msk   (0x1UL << I3CS_VTGTADDR_ENABLE_Pos)          /*!< I3CS_T::VTGTADDR: ENABLE Mask     */

/* VTGTMID ------------------------------------------------------------------*/
#define I3CS_VTGTMID_PIDTYPE_Pos   (0U)                                         /*!< I3CS_T::VTGTMID: PIDTYPE Position */
#define I3CS_VTGTMID_PIDTYPE_Msk   (0x1UL << I3CS_VTGTMID_PIDTYPE_Pos)          /*!< I3CS_T::VTGTMID: PIDTYPE Mask     */

#define I3CS_VTGTMID_MID_Pos       (1U)                                         /*!< I3CS_T::VTGTMID: MID Position */
#define I3CS_VTGTMID_MID_Msk       (0x7FFFUL << I3CS_VTGTMID_MID_Pos)           /*!< I3CS_T::VTGTMID: MID Mask     */

/* VTGTPID ------------------------------------------------------------------*/
#define I3CS_VTGTPID_ADDLMEAN_Pos  (0U)                                         /*!< I3CS_T::VTGTPID: ADDLMEAN Position */
#define I3CS_VTGTPID_ADDLMEAN_Msk  (0xFFFUL << I3CS_VTGTPID_ADDLMEAN_Pos)       /*!< I3CS_T::VTGTPID: ADDLMEAN Mask     */

#define I3CS_VTGTPID_INSTID_Pos    (12U)                                        /*!< I3CS_T::VTGTPID: INSTID Position */
#define I3CS_VTGTPID_INSTID_Msk    (0xFUL << I3CS_VTGTPID_INSTID_Pos)           /*!< I3CS_T::VTGTPID: INSTID Mask     */

#define I3CS_VTGTPID_PARTID_Pos    (16U)                                        /*!< I3CS_T::VTGTPID: PARTID Position */
#define I3CS_VTGTPID_PARTID_Msk    (0xFFFFUL << I3CS_VTGTPID_PARTID_Pos)        /*!< I3CS_T::VTGTPID: PARTID Mask     */

/* VTGTCHAR -----------------------------------------------------------------*/
#define I3CS_VTGTCHAR_MXDSLIMT_Pos (0U)                                         /*!< I3CS_T::VTGTCHAR: MXDSLIMT Position */
#define I3CS_VTGTCHAR_MXDSLIMT_Msk (0x1UL << I3CS_VTGTCHAR_MXDSLIMT_Pos)        /*!< I3CS_T::VTGTCHAR: MXDSLIMT Mask     */

#define I3CS_VTGTCHAR_IBICAP_Pos   (1U)                                         /*!< I3CS_T::VTGTCHAR: IBICAP Position */
#define I3CS_VTGTCHAR_IBICAP_Msk   (0x1UL << I3CS_VTGTCHAR_IBICAP_Pos)          /*!< I3CS_T::VTGTCHAR: IBICAP Mask     */

#define I3CS_VTGTCHAR_IBIPL_Pos    (2U)                                         /*!< I3CS_T::VTGTCHAR: IBIPL Position */
#define I3CS_VTGTCHAR_IBIPL_Msk    (0x1UL << I3CS_VTGTCHAR_IBIPL_Pos)           /*!< I3CS_T::VTGTCHAR: IBIPL Mask     */

#define I3CS_VTGTCHAR_OLINECAP_Pos (3U)                                         /*!< I3CS_T::VTGTCHAR: OLINECAP Position */
#define I3CS_VTGTCHAR_OLINECAP_Msk (0x1UL << I3CS_VTGTCHAR_OLINECAP_Pos)        /*!< I3CS_T::VTGTCHAR: OLINECAP Mask     */

#define I3CS_VTGTCHAR_BRIDGEID_Pos (4U)                                         /*!< I3CS_T::VTGTCHAR: BRIDGEID Position */
#define I3CS_VTGTCHAR_BRIDGEID_Msk (0x1UL << I3CS_VTGTCHAR_BRIDGEID_Pos)        /*!< I3CS_T::VTGTCHAR: BRIDGEID Mask     */

#define I3CS_VTGTCHAR_HDRCAP_Pos   (5U)                                         /*!< I3CS_T::VTGTCHAR: HDRCAP Position */
#define I3CS_VTGTCHAR_HDRCAP_Msk   (0x1UL << I3CS_VTGTCHAR_HDRCAP_Pos)          /*!< I3CS_T::VTGTCHAR: HDRCAP Mask     */

#define I3CS_VTGTCHAR_DEVROLE_Pos  (6U)                                         /*!< I3CS_T::VTGTCHAR: DEVROLE Position */
#define I3CS_VTGTCHAR_DEVROLE_Msk  (0x3UL << I3CS_VTGTCHAR_DEVROLE_Pos)         /*!< I3CS_T::VTGTCHAR: DEVROLE Mask     */

#define I3CS_VTGTCHAR_DCR_Pos      (8U)                                         /*!< I3CS_T::VTGTCHAR: DCR Position */
#define I3CS_VTGTCHAR_DCR_Msk      (0xFFUL << I3CS_VTGTCHAR_DCR_Pos)            /*!< I3CS_T::VTGTCHAR: DCR Mask     */

#define I3CS_VTGTCHAR_HDRCAPV_Pos  (16U)                                        /*!< I3CS_T::VTGTCHAR: HDRCAPV Position */
#define I3CS_VTGTCHAR_HDRCAPV_Msk  (0xFFUL << I3CS_VTGTCHAR_HDRCAPV_Pos)        /*!< I3CS_T::VTGTCHAR: HDRCAPV Mask     */


/**@}*/ /* I3CS_CONST */
/**@}*/ /* end of I3CS register group */

/**@}*/ /* end of REGISTER group */

#if defined ( __CC_ARM   )
#pragma no_anon_unions
#endif

#endif /* __I3CS_REG_H__ */
