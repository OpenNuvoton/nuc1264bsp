/******************************************************************************
 * @file     startup_nuc1264.c
 * @brief    CMSIS-Core(M) Device Startup File for
 *           Device nuc1264
 * @version  V1.0.0
 * @date     November 5, 2025
 ******************************************************************************/
/*
 * Copyright (c) 2009-2021 Arm Limited. All rights reserved.
 * Copyright (c) 2025 Nuvoton Technology Corp. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "NuMicro.h"

/*---------------------------------------------------------------------------
  External References
 *---------------------------------------------------------------------------*/
extern uint32_t __INITIAL_SP;
extern uint32_t __STACK_LIMIT;

#if defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)

# if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
// armclang (ARM Compiler 6)
#ifdef __STACK_SEAL
# undef __STACK_SEAL
# define __STACK_SEAL              Image$$STACKSEAL$$Base
#endif

# elif defined(__GNUC__)
// GNU C (GCC)
// armclang (ARM Compiler 6)
#  ifdef __STACK_SEAL
#   undef __STACK_SEAL
#   define __STACK_SEAL              __StackSeal
#  endif
# else
// Other compiler
# endif

extern uint64_t __STACK_SEAL;
#endif


extern __NO_RETURN void __PROGRAM_START(void);

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
uint32_t ProcessHardFault(uint32_t lr, uint32_t msp, uint32_t psp);

/*---------------------------------------------------------------------------
  Internal References
 *---------------------------------------------------------------------------*/
__NO_RETURN void Reset_Handler  (void);
void Default_Handler(void);

/*---------------------------------------------------------------------------
  Exception / Interrupt Handler
 *---------------------------------------------------------------------------*/
/* Exceptions */
void NMI_Handler            (void) __attribute__ ((weak, alias("Default_Handler")));
void HardFault_Handler      (void) __attribute__ ((weak));
void MemManage_Handler      (void) __attribute__ ((weak, alias("Default_Handler")));
void BusFault_Handler       (void) __attribute__ ((weak, alias("Default_Handler")));
void UsageFault_Handler     (void) __attribute__ ((weak, alias("Default_Handler")));
void SecureFault_Handler    (void) __attribute__ ((weak, alias("Default_Handler")));
void SVC_Handler            (void) __attribute__ ((weak, alias("Default_Handler")));
void DebugMon_Handler       (void) __attribute__ ((weak, alias("Default_Handler")));
void PendSV_Handler         (void) __attribute__ ((weak, alias("Default_Handler")));
void SysTick_Handler        (void) __attribute__ ((weak, alias("Default_Handler")));

/* Device specific interrupt handler */
void BOD_IRQHandler     (void) __attribute__ ((weak, alias("Default_Handler")));
void WDT_IRQHandler     (void) __attribute__ ((weak, alias("Default_Handler")));
void EINT024_IRQHandler (void) __attribute__ ((weak, alias("Default_Handler")));
void EINT135_IRQHandler (void) __attribute__ ((weak, alias("Default_Handler")));
void GPAB_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void GPCDF_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void BPWM0_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void BPWM1_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void TMR0_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void TMR1_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void TMR2_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void TMR3_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void UART0_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void UART1_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI0_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI1_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void BPWM2_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void BPWM3_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C0_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C1_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void I2C2_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void PDMA_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void PWRWU_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void ADC_IRQHandler     (void) __attribute__ ((weak, alias("Default_Handler")));
void LLSI0_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void LLSI1_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void LLSI2_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void LLSI3_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void LLSI4_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void LLSI5_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void SPI2_IRQHandler    (void) __attribute__ ((weak, alias("Default_Handler")));
void UART2_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));
void I3CS1_IRQHandler   (void) __attribute__ ((weak, alias("Default_Handler")));


/*----------------------------------------------------------------------------
  Exception / Interrupt Vector table
 *----------------------------------------------------------------------------*/

#if defined ( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

/* Device specific interrupt handler */
extern const VECTOR_TABLE_Type __VECTOR_TABLE[161];
/**
 * @static_deviation
 * <b>Rule:</b> unknownMacro (Cppcheck native)<br>
 * <b>Location:</b> __VECTOR_TABLE_ATTRIBUTE<br>
 * <b>Justification:</b> The CMSIS compiler-specific header defines this macro as
 * the required vector-table section attribute. Cppcheck cannot resolve it without
 * the target compiler configuration, so this local diagnostic is suppressed.
 */
/* cppcheck-suppress unknownMacro */
       const VECTOR_TABLE_Type __VECTOR_TABLE[161] __VECTOR_TABLE_ATTRIBUTE = {
  (VECTOR_TABLE_Type)(&__INITIAL_SP),  /*     Initial Stack Pointer */
  Reset_Handler,                       /*     Reset Handler */
  NMI_Handler,                         /* -14 NMI Handler */
  HardFault_Handler,                   /* -13 Hard Fault Handler */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  SVC_Handler,                         /*  -5 SVCall Handler */
  0,                                   /*     Reserved */
  0,                                   /*     Reserved */
  PendSV_Handler,                      /*  -2 PendSV Handler */
  SysTick_Handler,                     /*  -1 SysTick Handler */

  /* Interrupts */
  BOD_IRQHandler,                      /*   0: Brown-Out Low Voltage Detected Interrupt */
  WDT_IRQHandler,                      /*   1: Watch Dog Timer Interrupt */
  EINT024_IRQHandler,                  /*   2: EINT0, EINT2 and EINT4 Interrupt */
  EINT135_IRQHandler,                  /*   3: EINT1 and EINT3 Interrupt */
  GPAB_IRQHandler,                     /*   4: GPIO PA/PB Interrupt */
  GPCDF_IRQHandler,                    /*   5: GPIO PC/PD/PF Interrupt */
  BPWM0_IRQHandler,                    /*   6: BPWM0 Interrupt */
  BPWM1_IRQHandler,                    /*   7: BPWM1 Interrupt */
  TMR0_IRQHandler,                     /*   8: Timer 0 Interrupt */
  TMR1_IRQHandler,                     /*   9: Timer 1 Interrupt */
  TMR2_IRQHandler,                     /*  10: Timer 2 Interrupt */
  TMR3_IRQHandler,                     /*  11: Timer 3 Interrupt */
  UART0_IRQHandler,                    /*  12: UART0 Interrupt */
  UART1_IRQHandler,                    /*  13: UART1 Interrupt */
  SPI0_IRQHandler,                     /*  14: SPI0 Interrupt */
  SPI1_IRQHandler,                     /*  15: SPI1 Interrupt */
  BPWM2_IRQHandler,                    /*  16: BPWM2 Interrupt */
  BPWM3_IRQHandler,                    /*  17: BPWM3 Interrupt */
  I2C0_IRQHandler,                     /*  18: I2C0 Interrupt */
  I2C1_IRQHandler,                     /*  19: I2C1 Interrupt */
  I2C2_IRQHandler,                     /*  20: I2C2 Interrupt */
  Default_Handler,                     /*  21: Reserved */
  Default_Handler,                     /*  22: Reserved */
  Default_Handler,                     /*  23: Reserved */
  Default_Handler,                     /*  24: Reserved */
  Default_Handler,                     /*  25: Reserved */
  PDMA_IRQHandler,                     /*  26: PDMA Interrupt */
  Default_Handler,                     /*  27: Reserved */
  PWRWU_IRQHandler,                    /*  28: Power Wake-up Interrupt */
  ADC_IRQHandler,                      /*  29: ADC Interrupt */
  Default_Handler,                     /*  30: Reserved */
  Default_Handler,                     /*  31: Reserved */
  LLSI0_IRQHandler,                    /*  32: LLSI0 Interrupt */
  LLSI1_IRQHandler,                    /*  33: LLSI1 Interrupt */
  LLSI2_IRQHandler,                    /*  34: LLSI2 Interrupt */
  LLSI3_IRQHandler,                    /*  35: LLSI3 Interrupt */
  LLSI4_IRQHandler,                    /*  36: LLSI4 Interrupt */
  LLSI5_IRQHandler,                    /*  37: LLSI5 Interrupt */
  Default_Handler,                     /*  38: Reserved */
  Default_Handler,                     /*  39: Reserved */
  Default_Handler,                     /*  40: Reserved */
  Default_Handler,                     /*  41: Reserved */
  SPI2_IRQHandler,                     /*  42: SPI2 Interrupt */
  UART2_IRQHandler,                    /*  43: UART2 Interrupt */
  Default_Handler,                     /*  44: Reserved */
  I3CS1_IRQHandler,                    /*  45: I3CS1 Interrupt */
};

#if defined ( __GNUC__ )
#pragma GCC diagnostic pop
#endif

/*---------------------------------------------------------------------------
  Reset Handler called on controller reset
 *---------------------------------------------------------------------------*/
__NO_RETURN void Reset_Handler(void)
{
  __set_PSP((uint32_t)(&__INITIAL_SP));

  __set_MSPLIM((uint32_t)(&__STACK_LIMIT));
  __set_PSPLIM((uint32_t)(&__STACK_LIMIT));

#if defined(__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U) && defined(__GNUCC__)
  __TZ_set_STACKSEAL_S((uint32_t *)(&__STACK_SEAL));
#endif

  SystemInit();                    /* CMSIS System Initialization */
  __PROGRAM_START();               /* Enter PreMain (C library entry point) */
}


#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wmissing-noreturn"
#endif

/*---------------------------------------------------------------------------
  Hard Fault Handler
 *---------------------------------------------------------------------------*/
__WEAK void HardFault_Handler(void)
{
    __ASM(
        "MOV     R0, LR  \n"
        "MRS     R1, MSP \n"
        "MRS     R2, PSP \n"
        "LDR     R3, =ProcessHardFault \n"
        "BLX     R3 \n"
        "BX      R0 \n"
    );
}

/*---------------------------------------------------------------------------
  Default Handler for Exceptions / Interrupts
 *---------------------------------------------------------------------------*/
void Default_Handler(void)
{
  while(1){}
}

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic pop
#endif
