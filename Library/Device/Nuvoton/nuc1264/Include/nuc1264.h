/**************************************************************************//**
 * @file     nuc1264.h
 * @version  V3.0
 * @brief    NUC1264 Series Peripheral Access Layer Header File
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2022 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/

/**
  \mainpage Introduction
  *
  *
  * This user manual describes the usage of NUC1264 MCU device driver
  *
  * <b>Disclaimer</b>
  *
  * The Software is furnished "AS IS", without warranty as to performance or results, and
  * the entire risk as to performance or results is assumed by YOU. Nuvoton disclaims all
  * warranties, express, implied or otherwise, with regard to the Software, its use, or
  * operation, including without limitation any and all warranties of merchantability, fitness
  * for a particular purpose, and non-infringement of intellectual property rights.
  *
  * <b>Copyright Notice</b>
  *
  * Copyright (C) 2022~2024 Nuvoton Technology Corp. All rights reserved.
  */

#ifndef __NUC1264_H__
#define __NUC1264_H__


#include "irqn.h"                       /*!< NUC1264 Interrupt Number Definition                 */


/*
 * ==========================================================================
 * ----------- Processor and Core Peripheral Section ------------------------
 * ==========================================================================
 */

/* Configuration of the Cortex-M0 Processor and Core Peripherals */
#define __MPU_PRESENT           0       /*!< m23 does not provide a MPU present or not       */
#define __NVIC_PRIO_BITS        2       /*!< m23 Supports 2 Bits for the Priority Levels     */
#define __Vendor_SysTickConfig  0       /*!< Set to 1 if different SysTick Config is used         */
#define __FPU_PRESENT           0
#ifndef __SOFTFP__
# define __SOFTFP__             1
#endif
#define __VTOR_PRESENT          1       /*!< m23 provides VTOR register                     */

#include "core_cm23.h"                   /*!< Cortex-M23 processor and core peripherals           */
#include "system_nuc1264.h"              /*!< NUC1264 System                                      */


#if defined ( __CC_ARM   )
#pragma anon_unions
#endif


/******************************************************************************/
/*                Device Specific Peripheral registers structures             */
/******************************************************************************/

#include "fmc_reg.h"
#include "i2c_reg.h"
#include "clk_reg.h"
#include "gpio_reg.h"
#include "sys_reg.h"
#include "uart_reg.h"
#include "llsi_reg.h"
#include "spi_reg.h"
#include "adc_reg.h"
#include "bpwm_reg.h"
#include "pdma_reg.h"
#include "timer_reg.h"
#include "wdt_reg.h"
#include "wwdt_reg.h"
#include "crc_reg.h"
#include "i3cs_reg.h"


/******************************************************************************/
/*                         Peripheral memory map                              */
/******************************************************************************/
/** @addtogroup PERIPHERAL_BASE Peripheral Memory Base
  Memory Mapped Structure for Series Peripheral
  @{
 */
/* Peripheral and SRAM base address */
#define FLASH_BASE          ((     uint32_t)0x00000000)
#define SRAM_BASE           ((     uint32_t)0x20000000)
#define AHB_BASE            ((     uint32_t)0x50000000)
#define APB1_BASE           ((     uint32_t)0x40000000)
#define APB2_BASE           ((     uint32_t)0x40100000)

/* Peripheral memory map */
#define GPIO_BASE           (AHB_BASE     + 0x4000UL)                   /*!< GPIO Base Address                                   */
#define PA_BASE             (GPIO_BASE              )                   /*!< GPIO PA Base Address                                */
#define PB_BASE             (GPIO_BASE    + 0x0040UL)                   /*!< GPIO PB Base Address                                */
#define PC_BASE             (GPIO_BASE    + 0x0080UL)                   /*!< GPIO PC Base Address                                */
#define PD_BASE             (GPIO_BASE    + 0x00C0UL)                   /*!< GPIO PD Base Address                                */
#define PF_BASE             (GPIO_BASE    + 0x0140UL)                   /*!< GPIO PF Base Address                                */
#define GPIO_DBCTL_BASE     (GPIO_BASE    + 0x0180UL)                   /*!< GPIO De-bounce Cycle Control Base Address           */
#define GPIO_PIN_DATA_BASE  (GPIO_BASE    + 0x0200UL)                   /*!< GPIO Pin Data Input/Output Control Base Address     */

#define UART0_BASE          (APB1_BASE    + 0x50000UL)                  /*!< UART0 Base Address                               */
#define UART1_BASE          (APB2_BASE    + 0x50000UL)                  /*!< UART1 Base Address                               */
#define UART2_BASE          (APB1_BASE    + 0x80000UL)                  /*!< UART2 Base Address                               */

#define TIMER0_BASE         (APB1_BASE    + 0x10000UL)                  /*!< Timer0 Base Address                              */
#define TIMER1_BASE         (APB1_BASE    + 0x10020UL)                  /*!< Timer1 Base Address                              */
#define TIMER2_BASE         (APB2_BASE    + 0x10000UL)                  /*!< Timer2 Base Address                              */
#define TIMER3_BASE         (APB2_BASE    + 0x10020UL)                  /*!< Timer3 Base Address                              */

#define WDT_BASE            (APB1_BASE    + 0x4000UL)                   /*!< Watch Dog Timer Base Address                     */

#define WWDT_BASE           (APB1_BASE    + 0x4100UL)                   /*!< Window Watch Dog Timer Base Address              */

#define SPI0_BASE           (APB1_BASE    + 0x30000UL)                  /*!< SPI0 Base Address                                */
#define SPI1_BASE           (APB1_BASE    + 0x34000UL)                  /*!< SPI1 Base Address                                */
#define SPI2_BASE           (APB2_BASE    + 0x30000UL)                  /*!< SPI2 Base Address                                */

#define I2C0_BASE           (APB1_BASE    + 0x20000UL)                  /*!< I2C0 Base Address                                */
#define I2C1_BASE           (APB2_BASE    + 0x20000UL)                  /*!< I2C1 Base Address                                */
#define I2C2_BASE           (APB1_BASE    + 0x24000UL)                  /*!< I2C2 Base Address                                */

#define ADC_BASE            (APB1_BASE    + 0xE0000UL)                  /*!< ADC Base Address                                 */

#define CLK_BASE            (AHB_BASE     + 0x00200UL)                  /*!< System Clock Controller Base Address             */

#define SYS_BASE            (AHB_BASE     + 0x00000UL)                  /*!< System Global Controller Base Address            */

#define INT_BASE            (AHB_BASE     + 0x00300UL)                  /*!< Interrupt Source Controller Base Address         */

#define FMC_BASE            (AHB_BASE     + 0x0C000UL)                  /*!< Flash Memory Controller Base Address             */

#define BPWM0_BASE          (APB1_BASE    + 0x40000UL)                  /*!< BPWM0 Base Address                               */
#define BPWM1_BASE          (APB2_BASE    + 0x40000UL)                  /*!< BPWM1 Base Address                               */
#define BPWM2_BASE          (APB1_BASE    + 0x44000UL)                  /*!< BPWM2 Base Address                               */
#define BPWM3_BASE          (APB2_BASE    + 0x44000UL)                  /*!< BPWM3 Base Address                               */

#define CRC_BASE            (AHB_BASE     + 0x18000UL)                  /*!< CRC Base Address                                 */

#define PDMA_BASE           (AHB_BASE     + 0x08000UL)                  /*!< PDMA Base Address                                */

#define LLSI0_BASE          (APB1_BASE    + 0x54000UL)                  /*!< LLSI0 Base Address                               */
#define LLSI1_BASE          (APB2_BASE    + 0x54000UL)                  /*!< LLSI1 Base Address                               */
#define LLSI2_BASE          (APB1_BASE    + 0x54200UL)                  /*!< LLSI2 Base Address                               */
#define LLSI3_BASE          (APB2_BASE    + 0x54200UL)                  /*!< LLSI3 Base Address                               */
#define LLSI4_BASE          (APB1_BASE    + 0x54400UL)                  /*!< LLSI4 Base Address                               */
#define LLSI5_BASE          (APB2_BASE    + 0x54400UL)                  /*!< LLSI5 Base Address                               */

#define ACMP01_BASE         (APB1_BASE    + 0xD0000UL)                  /*!< ACMP01 Base Address                              */
#define ACMP23_BASE         (APB2_BASE    + 0xD0000UL)                  /*!< ACMP23 Base Address                              */


#define DAC0_BASE           (APB1_BASE    + 0xF0000UL)                  /*!< DAC0 Base Address                                */
#define DAC1_BASE           (APB1_BASE    + 0xF0040UL)                  /*!< DAC1 Base Address                                */
#define DAC2_BASE           (APB1_BASE    + 0xF0080UL)                  /*!< DAC2 Base Address                                */
#define DAC3_BASE           (APB1_BASE    + 0xF00C0UL)                  /*!< DAC3 Base Address                                */

#define I3CS1_BASE          (APB2_BASE    + 0x70000UL)                  /*!< I3CS1 Base Address                               */


/**@}*/ /* PERIPHERAL_BASE */

/******************************************************************************/
/*                         Peripheral declaration                             */
/******************************************************************************/

/** @addtogroup PMODULE Peripheral Pointer
  The Declaration of Peripheral Pointer
  @{
 */
#define PA                  ((GPIO_T *) PA_BASE)                        /*!< GPIO PORTA Configuration Struct                        */
#define PB                  ((GPIO_T *) PB_BASE)                        /*!< GPIO PORTB Configuration Struct                        */
#define PC                  ((GPIO_T *) PC_BASE)                        /*!< GPIO PORTC Configuration Struct                        */
#define PD                  ((GPIO_T *) PD_BASE)                        /*!< GPIO PORTD Configuration Struct                        */
#define PF                  ((GPIO_T *) PF_BASE)                        /*!< GPIO PORTF Configuration Struct                        */
#define GPIO                ((GPIO_DBCTL_T *) GPIO_DBCTL_BASE)          /*!< Interrupt De-bounce Cycle Control Configuration Struct */

#define UART0               ((UART_T *) UART0_BASE)                     /*!< UART0 Configuration Struct                       */
#define UART1               ((UART_T *) UART1_BASE)                     /*!< UART1 Configuration Struct                       */
#define UART2               ((UART_T *) UART2_BASE)                     /*!< UART2 Configuration Struct                       */

#define TIMER0              ((TIMER_T *) TIMER0_BASE)                   /*!< TIMER0 Configuration Struct                      */
#define TIMER1              ((TIMER_T *) TIMER1_BASE)                   /*!< TIMER1 Configuration Struct                      */
#define TIMER2              ((TIMER_T *) TIMER2_BASE)                   /*!< TIMER2 Configuration Struct                      */
#define TIMER3              ((TIMER_T *) TIMER3_BASE)                   /*!< TIMER3 Configuration Struct                      */

#define WDT                 ((WDT_T *) WDT_BASE)                        /*!< Watch Dog Timer Configuration Struct             */

#define WWDT                ((WWDT_T *) WWDT_BASE)                      /*!< Window Watch Dog Timer Configuration Struct      */

#define SPI0                ((SPI_T *) SPI0_BASE)                       /*!< SPI0 Configuration Struct                        */
#define SPI1                ((SPI_T *) SPI1_BASE)                       /*!< SPI1 Configuration Struct                        */
#define SPI2                ((SPI_T *) SPI2_BASE)                       /*!< SPI2 Configuration Struct                        */

#define I2C0                ((I2C_T *) I2C0_BASE)                       /*!< I2C0 Configuration Struct                        */
#define I2C1                ((I2C_T *) I2C1_BASE)                       /*!< I2C1 Configuration Struct                        */
#define I2C2                ((I2C_T *) I2C2_BASE)                       /*!< I2C2 Configuration Struct                        */

#define ADC                 ((ADC_T *) ADC_BASE)                        /*!< ADC Configuration Struct                         */

#define CLK                 ((CLK_T *) CLK_BASE)                        /*!< System Clock Controller Configuration Struct     */

#define SYS                 ((SYS_T *) SYS_BASE)                        /*!< System Global Controller Configuration Struct    */

#define SYSINT              ((SYS_INT_T *) INT_BASE)                    /*!< Interrupt Source Controller Configuration Struct */

#define FMC                 ((FMC_T *) FMC_BASE)                        /*!< Flash Memory Controller */

#define BPWM0               ((BPWM_T *) BPWM0_BASE)                     /*!< BPWM0 Configuration Struct                        */
#define BPWM1               ((BPWM_T *) BPWM1_BASE)                     /*!< BPWM1 Configuration Struct                        */
#define BPWM2               ((BPWM_T *) BPWM2_BASE)                     /*!< BPWM2 Configuration Struct                        */
#define BPWM3               ((BPWM_T *) BPWM3_BASE)                     /*!< BPWM3 Configuration Struct                        */

#define CRC                 ((CRC_T *) CRC_BASE)                        /*!< CRC Configuration Struct                          */

#define PDMA                ((PDMA_T *) PDMA_BASE)                      /*!< PDMA Configuration Struct                         */

#define LLSI0               ((LLSI_T *) LLSI0_BASE)                     /*!< LLSI0 Configuration Struct                        */
#define LLSI1               ((LLSI_T *) LLSI1_BASE)                     /*!< LLSI1 Configuration Struct                        */
#define LLSI2               ((LLSI_T *) LLSI2_BASE)                     /*!< LLSI2 Configuration Struct                        */
#define LLSI3               ((LLSI_T *) LLSI3_BASE)                     /*!< LLSI3 Configuration Struct                        */
#define LLSI4               ((LLSI_T *) LLSI4_BASE)                     /*!< LLSI4 Configuration Struct                        */
#define LLSI5               ((LLSI_T *) LLSI5_BASE)                     /*!< LLSI5 Configuration Struct                        */

#define ACMP01              ((ACMP_T *) ACMP01_BASE)                    /*!< ACMP01 Configuration Struct                       */
#define ACMP23              ((ACMP_T *) ACMP23_BASE)                    /*!< ACMP23 Configuration Struct                       */

#define DAC0                ((DAC_T *) DAC0_BASE)                       /*!< DAC0 Configuration Struct                         */
#define DAC1                ((DAC_T *) DAC1_BASE)                       /*!< DAC1 Configuration Struct                         */
#define DAC2                ((DAC_T *) DAC2_BASE)                       /*!< DAC2 Configuration Struct                         */
#define DAC3                ((DAC_T *) DAC3_BASE)                       /*!< DAC3 Configuration Struct                         */

#define I3CS1               ((I3CS_T *) I3CS1_BASE)                  	/*!< I3CS1 Configuration Struct                        */
#define I3C1                ((I3CS_T *) I3CS1_BASE)                  	/*!< I3C1 Configuration Struct                         */

/**@}*/ /* end of group PMODULE */


/******************************************************************************/
/*                         Peripheral header files                            */
/******************************************************************************/
#include "sys.h"
#include "clk.h"
#include "adc.h"
#include "fmc.h"
#include "gpio.h"
#include "i2c.h"
#include "bpwm.h"
#include "spi.h"
#include "timer.h"
#include "wdt.h"
#include "wwdt.h"
#include "uart.h"
#include "crc.h"
#include "pdma.h"
#include "llsi.h"
#include "i3cs.h"
#include "i3c.h"


/**
 * Initialize the system clock
 *
 * @param  None
 * @return None
 *
 * @brief  Setup the microcontroller system
 *         Initialize the PLL and update the SystemFrequency variable
 */
extern void SystemInit(void);


//=============================================================================
typedef volatile unsigned char  vu8;
typedef volatile unsigned int   vu32;
typedef volatile unsigned short vu16;
#define M8(adr)  (*((vu8  *) (adr)))
#define M16(adr) (*((vu16 *) (adr)))
#define M32(adr) (*((vu32 *) (adr)))

#define outpw(port,value)   (*((volatile unsigned int *)(port))=(value))
#define inpw(port)          ((*((volatile unsigned int *)(port))))
#define outpb(port,value)   (*((volatile unsigned char *)(port))=(value))
#define inpb(port)          ((*((volatile unsigned char *)(port))))
#define outps(port,value)   (*((volatile unsigned short *)(port))=(value))
#define inps(port)          ((*((volatile unsigned short *)(port))))

#define outp32(port,value)  (*((volatile unsigned int *)(port))=(value))
#define inp32(port)         ((*((volatile unsigned int *)(port))))
#define outp8(port,value)   (*((volatile unsigned char *)(port))=(value))
#define inp8(port)          ((*((volatile unsigned char *)(port))))
#define outp16(port,value)  (*((volatile unsigned short *)(port))=(value))
#define inp16(port)         ((*((volatile unsigned short *)(port))))


#define E_SUCCESS   0
#ifndef NULL
#define NULL        0
#endif

#define TRUE        1
#define FALSE       0

#define ENABLE      1
#define DISABLE     0

/* Bit Mask Definitions */
#define BIT0    0x00000001
#define BIT1    0x00000002
#define BIT2    0x00000004
#define BIT3    0x00000008
#define BIT4    0x00000010
#define BIT5    0x00000020
#define BIT6    0x00000040
#define BIT7    0x00000080
#define BIT8    0x00000100
#define BIT9    0x00000200
#define BIT10   0x00000400
#define BIT11   0x00000800
#define BIT12   0x00001000
#define BIT13   0x00002000
#define BIT14   0x00004000
#define BIT15   0x00008000
#define BIT16   0x00010000
#define BIT17   0x00020000
#define BIT18   0x00040000
#define BIT19   0x00080000
#define BIT20   0x00100000
#define BIT21   0x00200000
#define BIT22   0x00400000
#define BIT23   0x00800000
#define BIT24   0x01000000
#define BIT25   0x02000000
#define BIT26   0x04000000
#define BIT27   0x08000000
#define BIT28   0x10000000
#define BIT29   0x20000000
#define BIT30   0x40000000
#define BIT31   0x80000000


/* Byte Mask Definitions */
#define BYTE0_Msk               (0x000000FF)
#define BYTE1_Msk               (0x0000FF00)
#define BYTE2_Msk               (0x00FF0000)
#define BYTE3_Msk               (0xFF000000)

#define _GET_BYTE0(u32Param)    (((u32Param) & BYTE0_Msk)      )  /*!< Extract Byte 0 (Bit  0~ 7) from parameter u32Param */
#define _GET_BYTE1(u32Param)    (((u32Param) & BYTE1_Msk) >>  8)  /*!< Extract Byte 1 (Bit  8~15) from parameter u32Param */
#define _GET_BYTE2(u32Param)    (((u32Param) & BYTE2_Msk) >> 16)  /*!< Extract Byte 2 (Bit 16~23) from parameter u32Param */
#define _GET_BYTE3(u32Param)    (((u32Param) & BYTE3_Msk) >> 24)  /*!< Extract Byte 3 (Bit 24~31) from parameter u32Param */

#endif
