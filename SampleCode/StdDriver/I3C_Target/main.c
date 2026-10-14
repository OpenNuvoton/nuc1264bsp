/**************************************************************************//**
 * @file     main.c
 * @version  V3.00
 * @brief    Demonstrates how to initialize one I3C Main Target and Two Virtual Targets to response command from the I3C Controller.
 *           This sample code needs to use two boards.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2026 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include "NuMicro.h"

#include "i3c_DeviceFunc.h"


/*---------------------------------------------------------------------------------------------------------*/
/* Functions and variables declaration                                                                     */
/*---------------------------------------------------------------------------------------------------------*/
void SYS_Init(void);
void UART_Init(void);

/*---------------------------------------------------------------------------------------------------------*/
/*  MAIN function                                                                                          */
/*---------------------------------------------------------------------------------------------------------*/
int main(void)
{
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Init System, peripheral clock and multi-function I/O */
    SYS_Init();

    /* Init UART0 for printf */
    UART_Init();

    printf("\n\nCPU @ %d Hz\n", SystemCoreClock);
    printf("+---------------------------------+\n");
    printf("|    I3C Target Sample Code       |\n");
    printf("|        - One Main Target        |\n");
    printf("|        - Two Virtual Targets    |\n");
    printf("+---------------------------------+\n\n");

    /* Set multi-function pins for I3CS1 pin */
    SET_I3CS1_SDA_PA2();
    SET_I3CS1_SCL_PA3();

    /* Input Schmitt Trigger Enable */
    PA->SMTEN |= (GPIO_SMTEN_SMTEN2_Msk | GPIO_SMTEN_SMTEN3_Msk);

    printf("# I3C1 Target Settings:\n");
    printf("    - SDA on PA.2\n");
    printf("    - SCL on PA.3\n");
    printf("    - Main Static Address 0x%02x\n", g_I3CDev.main_target_sa);
    printf("# Supports:\n");
    printf("    - Response Dynamic Address Assignment (ENDTAA)\n");
    printf("    - Response Controller SDR and HDR-DDR Write/Read operations\n");
    printf("    - Send In-Band Interrupt Request\n");
    printf("# User can hit [Enter] to display the function menu.\n");
    printf("\n");

    if (DA_ASSIGNED_MODE == 1)
    {
        printf("[ Initiate a Hot-Join request immediately after I3C Target enabled ]\n\n");
    }
    else if (DA_ASSIGNED_MODE == 2)
    {
        printf("[ Initiate a Hot-Join request when a 7'h7E header on the bus ]\n\n");
    }
    else
    {
        printf("[ Wait Controller to send ENTDAA CCC ]\n\n");
    }

    /* Initialize the device as I3C Target Role */
    I3C_TargetRole(&g_I3CDev, 1);

    printf("[ Exit I3C Target ]\n\n");

    while(SYS->PDID) {}
}

void SYS_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init System Clock                                                                                       */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Enable HIRC clock */
    CLK_EnableXtalRC(CLK_PWRCTL_HIRCEN_Msk);

    /* Wait for HIRC clock ready */
    CLK_WaitClockReady(CLK_STATUS_HIRCSTB_Msk);

    /* Set core clock to 40MHz */
    CLK_SetHCLK(CLK_CLKSEL0_HCLKSEL_HIRC, CLK_CLKDIV0_HCLK(1));

    /* Enable UART0 module clock */
    CLK_EnableModuleClock(UART0_MODULE);

    /* Select UART0 module clock source as HIRC/2 and UART0 module clock divider as 1 */
    CLK_SetModuleClock(UART0_MODULE, CLK_CLKSEL1_UART0SEL_HIRC_DIV2, CLK_CLKDIV0_UART0(1));

    /*---------------------------------------------------------------------------------------------------------*/
    /* Init I/O Multi-function                                                                                 */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Set multi-function pins for UART0 RXD and TXD */
    SET_UART0_RXD_PB12();
    SET_UART0_TXD_PB13();
}

void UART_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init UART                                                                                               */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Reset UART module */
    SYS_ResetModule(UART0_RST);

    /* Configure UART0 and set UART0 Baudrate */
    UART_Open(DEBUG_PORT, 115200);
}
