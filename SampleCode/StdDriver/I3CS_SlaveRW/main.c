/**************************************************************************//**
 * @file     main.c
 * @version  V3.00
 * @brief    Demonstrate how to use I3C1 Slave to reveive and transmit the data from a Master.
 *           This sample code needs to use two boards.
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (C) 2022 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "NuMicro.h"


//#define DGBINT          printf
#define DGBINT(...)

/*---------------------------------------------------------------------------------------------------------*/
/* Functions and variables declaration                                                                     */
/*---------------------------------------------------------------------------------------------------------*/
#define I3CS1_SA        (0x68)
#define I3CS1_MID       (0x8123UL)
#define I3CS1_PID       (0xA13573C0UL)

volatile uint32_t   g_RespQ[I3CS_DEVICE_RESP_QUEUE_CNT];
volatile uint32_t   g_RxBuf[I3CS_DEVICE_RX_BUF_CNT], g_TxBuf[I3CS_DEVICE_RX_BUF_CNT];
volatile uint32_t   g_u32IntSelMask = 0, g_u32IntOccurredMask = 0;
volatile uint32_t   g_u32RespStatus = I3CS_STS_NO_ERR;

int32_t I3CS_ProcessNoneRespInt(I3CS_T *i3cs, uint32_t i32IntMask);
int32_t I3CS_ProcessRespError(I3CS_T *i3cs, uint32_t u32RespStatus);
int32_t I3CS_ProcessSendResult(I3CS_T *i3cs);
int32_t I3CS_ProcessIBI(I3CS_T *i3cs, uint8_t u8MDB, uint32_t u32PLData, uint8_t u32PLLen);
void    PollingUARTCommand(void);
void SYS_Init(void);
void UART_Init(void);


/**
  * @brief  Process interrupt events except Response Ready interrupt.
  */
int32_t I3CS_ProcessNoneRespInt(I3CS_T *i3cs, uint32_t u32IntMask)
{
    if (u32IntMask & I3CS_INTEN_DA_ASSIGNED)
    {
        printf("[ Set I3C Dynamic Address 0x%02x ]\n\n", (uint32_t)I3CS_GET_I3CS_DA(i3cs));
    }
    if (u32IntMask & I3CS_INTEN_TRANSFER_ERR)
    {
        printf("[ Transfer error ]\n\n");
    }
    if (u32IntMask & I3CS_INTEN_READ_REQUEST)
    {
        printf("[ Master read request event ]\n\n");
    }    
    if (u32IntMask & I3CS_INTEN_CCC_UPDATED)
    {
        printf("[ CCC Updated event ]\n");
        if (i3cs->SLVEVNTS & I3CS_SLVEVNTS_MWLUPD_Msk)
        {
            i3cs->SLVEVNTS = I3CS_SLVEVNTS_MWLUPD_Msk;
            printf("\t* Updated MWL to 0x%x\n\n", (uint32_t)((i3cs->SLVMXLEN&I3CS_SLVMXLEN_MWL_Msk) >> I3CS_SLVMXLEN_MWL_Pos));
        }
        else if (i3cs->SLVEVNTS & I3CS_SLVEVNTS_MRLUPD_Msk)
        {
            i3cs->SLVEVNTS = I3CS_SLVEVNTS_MRLUPD_Msk;
            printf("\t* Updated MRL to 0x%x\n\n", (uint32_t)((i3cs->SLVMXLEN&I3CS_SLVMXLEN_MRL_Msk) >> I3CS_SLVMXLEN_MRL_Pos));
            /* Reset Data and Queue FIFO -> apply resume */
            I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, TRUE);
        }
        else 
        {
            printf("\t* Updated - ENTAS%d\n", (uint32_t)((i3cs->SLVEVNTS&I3CS_SLVEVNTS_ACTSTATE_Msk) >> I3CS_SLVEVNTS_ACTSTATE_Pos));
            printf("\t* Updated - HJEN %d\n", (uint32_t)((i3cs->SLVEVNTS&I3CS_SLVEVNTS_HJEN_Msk) >> I3CS_SLVEVNTS_HJEN_Pos));
            printf("\t* Updated - SIREN %d\n", (uint32_t)((i3cs->SLVEVNTS&I3CS_SLVEVNTS_SIREN_Msk) >> I3CS_SLVEVNTS_SIREN_Pos));
        }
    }
    if (u32IntMask & I3CS_INTEN_IBI_UPDATED)
    {
        printf("[ IBI Request status ]\n");
        if ((i3cs->SIRRESP & I3CS_SIRRESP_IBISTS_Msk) == I3CS_IBI_ACCEPTED)
        {
            /* IBI accepted by the Master */
            printf("\t* IBI accepted by the Master\n\n");
        }
        else if ((i3cs->SIRRESP & I3CS_SIRRESP_IBISTS_Msk) == I3CS_IBI_MASTER_TERMINATE)
        {
            /* IBI master early terminate */
            printf("\t* The Master early terminate\n\n");
            /* Clear Data and Queue FIFO */
            I3CS_ResetAndResume(i3cs, I3CS_RESET_ALL_QUEUE_AND_BUF, FALSE);
        }
        else if ((i3cs->SIRRESP & I3CS_SIRRESP_IBISTS_Msk) == I3CS_IBI_NOT_ATTEMPTED)
        {
            /* IBI NOT attempted */
            printf("\t* IBI NOT attempted\n\n");
        }
        else
        {
            printf("\t* Unexpected IBI status\n\n");
        }
    }
    
    return 0;
}

/**
  * @brief  Process response error event.
  */
int32_t I3CS_ProcessRespError(I3CS_T *i3cs, uint32_t u32RespStatus)
{
    printf("[ Resp Error 0x%x] ", (u32RespStatus >> I3CS_RESPQUE_ERRSTS_Pos));
    
    if (u32RespStatus == I3CS_RESP_CRC_ERR)
    {        
        printf("CRC error\n");
    }
    else if(u32RespStatus == I3CS_RESP_PARITY_ERR)
    {
        printf("Parity error\n");
    }
    else if(u32RespStatus == I3CS_RESP_FRAME_ERR)
    {
        printf("Frame error\n");
    }
    else if(u32RespStatus == I3CS_RESP_FLOW_ERR)
    {
        printf("Underflow/Overflow error\n");
    }
    else if(u32RespStatus == I3CS_RESP_MASTER_TERMINATE_ERR)
    {
        printf("Master early termination error\n");
    }
    else
    {
        printf("Unknow error\n");
    }

    if (I3CS_IS_PROTOCOL_ERR(i3cs))
    {
        printf("[ Device Protocol Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_UNDERFLOW_ERR(i3cs))
    {
        printf("[ Device Underflow Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_OVERFLOW_ERR(i3cs))
    {
        printf("[ Device Overflow Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_DATA_NOT_READY(i3cs))
    {
        printf("[ Device Data Not Ready Status ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_BUFFER_NOT_AVAIL(i3cs))
    {
        printf("[ Device Buffer Not Available Status ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    if (I3CS_IS_FRAME_ERR(i3cs))
    {
        printf("[ Device Frame Error ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
    }
    
    if (I3CS_IS_SLAVE_BUSY(i3cs))
    {    
        printf("[ Device Slave Busy Status ] (0x%04x)\n\n", I3CS_GET_DEVICE_STATUS(i3cs));
        printf("\tPerform FIFO/Queue reset then wait RESUME complete ... ");
        I3CS_RespErrorRecovery(I3CS1, g_u32RespStatus);
        printf("done.\n\n");
    }
    
    return 0;
}

/**
  * @brief  Process Target send result.
  */
int32_t I3CS_ProcessSendResult(I3CS_T *i3cs)
{
    volatile uint32_t i;
    volatile uint32_t u32CMDDoneBitMsk;
   
    u32CMDDoneBitMsk = I3CS1->EXTCMDFS;
    
    /* Process Tx Response */
    for (i=0; i<4UL; i++)
    {
        /* Check if valid finished cmd */
        if (u32CMDDoneBitMsk & (1<<i))
        {
            uint32_t err_sts;
            uint32_t dat_len;
            uint32_t tgt;
            uint32_t CmdRegVal[2];
            
            CmdRegVal[0] = I3CS1->EXTCMD[i].WORD1;
            CmdRegVal[1] = I3CS1->EXTCMD[i].WORD2;
            
            err_sts = (CmdRegVal[0] & I3CS_TGTCMDW1_ERRSTS_Msk);
            dat_len = ((CmdRegVal[1] & I3CS_TGTCMDW2_DATALEN_Msk) >> I3CS_TGTCMDW2_DATALEN_Pos);
           
            tgt = ((CmdRegVal[0] & I3CS_TGTCMDW1_ADDRIDX_Msk) >> I3CS_TGTCMDW1_ADDRIDX_Pos);
            
            if (err_sts == I3CS_TGTCMDSTS_NO_ERR)
            {
                printf("\t[ EXTCMD no ERROR ]\n");
                printf("\t[ %s Read ]\n", ((CmdRegVal[0] & I3CS_TGTCMDW1_CCC_Msk) == 0UL) ? "Private" : "CCC Direct");

                if (CmdRegVal[0] & I3CS_TGTCMDW1_FINITEDL_Msk)   //Finite length transfer
                {
                    printf("\t[ Target-%d, Remains %d-bytes ]\n", tgt, dat_len);
                }
                else
                {
                    printf("\t[ Target-%d, Transfer %d-bytes ]\n", tgt, dat_len);
                }
            }
            else
            {
                printf("\t[ EXTCMD ERROR Status : 0x%08x ] (CMD W1: 0x%08x)\n", err_sts, CmdRegVal[0]);
                if (I3CS1->CCCDEVS & I3CS_CCCDEVS_SLVBUSY_Msk)
                {
                    printf("\t# Target Busy \n");
                    I3CS_ResetAndResume(I3CS1, I3CS_RESET_ALL_QUEUE_AND_BUF, TRUE);
                }                            
            }
        }
    }
    
    return 0;
}

/**
  * @brief  Trigger Target In-Band Interrupt request.
  */
int32_t I3CS_ProcessIBI(I3CS_T *i3cs, uint8_t u8MDB, uint32_t u32PLData, uint8_t u32PLLen)
{
    printf("\nSend IBI MDB 0x%02x and Payload %d-bytes 0x%02x-0x%02x-0x%02x-0x%02x to Master.\n",
        u8MDB, u32PLLen, ((u32PLData>>0)&0xFF), ((u32PLData>>8)&0xFF), ((u32PLData>>16)&0xFF), ((u32PLData>>24)&0xFF));
    
    if (I3CS_SendIBIRequest(I3CS1, u8MDB, u32PLData, u32PLLen) != I3CS_STS_NO_ERR)
    {
        printf("\n\tIBI request has error.\n\n");
        return -1;
    }

    return 0;
}

/**
  * @brief  Parse UART input to achieve specific functions.
  */
void PollingUARTCommand(void)
{
    if ((DEBUG_PORT->FIFOSTS & UART_FIFOSTS_RXEMPTY_Msk) == 0U)
    {
        char mode;
        volatile uint32_t u32TimeOutCnt;
        
        mode = (char)DEBUG_PORT->DAT;            
        switch (mode)
        {
            case 'I':
                if (I3CS_IS_DA_VALID(I3CS1) == 0UL)
                {
                    printf("Target device at I2C mode, no action.\n\n");
                    break;
                }

                I3CS_ProcessIBI(I3CS1, 0xB0, 0xA0A1A2A3, 4);
                break;
                
            case 'P':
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
                break;

            default:
                printf("\n");
                printf("[I] Perform In-Band Interrupt Request \n");
                printf("[P] Enter to Power Down Mode \n");
                break;
        }
    }        
}

/**
  * @brief  The I3CS1 default IRQ, declared in startup_nuc1264.c.
  */
void I3CS1_IRQHandler(void)
{    
    volatile uint32_t int_sts;
    
    DGBINT("\n");
    
    int_sts = I3CS1->INTSTS;
    
    if (int_sts & I3CS_INTSTS_RESPQ_READY)
    {
        /* Read-only */
        /* Read RESPQUE to clear I3CS_INTSTS_RESPQ_READY */        
        DGBINT("[ INT ] RESPQ_READY\n");
        g_u32IntOccurredMask |= I3CS_INTSTS_RESPQ_READY;
        
        g_u32RespStatus = (uint32_t)I3CS_ParseRespQueue(I3CS1, (uint32_t *)(&g_RespQ[0]));
    }

    if (int_sts & I3CS_INTSTS_EXTCMD_FINISHED)
    {        
        /* Read-only */
        /* Read EXTCMDVLD to clear I3CS_INTSTS_EXTCMD_FINISHED */
        DGBINT("[ INT ] EXTCMD_FINISHED\n");        
        g_u32IntOccurredMask |= I3CS_INTSTS_EXTCMD_FINISHED;
        
        I3CS_ProcessSendResult(I3CS1);
    }
    
    if (int_sts & I3CS_INTSTS_CCC_UPDATED)
    {
        I3CS1->INTSTS = I3CS_INTSTS_CCC_UPDATED;
        
        DGBINT("[ INT ] CCC_UPDATED\n");
        g_u32IntOccurredMask |= I3CS_INTSTS_CCC_UPDATED;
    }    
    
    if (int_sts & I3CS_INTSTS_DA_ASSIGNED)
    {
        I3CS1->INTSTS = I3CS_INTSTS_DA_ASSIGNED;
        
        DGBINT("[ INT ] DA_ASSIGNED\n");
        g_u32IntOccurredMask |= I3CS_INTSTS_DA_ASSIGNED;
    }
    
    if (int_sts & I3CS_INTSTS_READ_REQUEST)
    {
        I3CS1->INTSTS = I3CS_INTSTS_READ_REQUEST;
        
        DGBINT("[ INT ] READ_REQUEST\n");
        g_u32IntOccurredMask |= I3CS_INTSTS_READ_REQUEST;
    }
    
    if (int_sts & I3CS_INTSTS_IBI_UPDATED)
    {
        I3CS1->INTSTS = I3CS_INTSTS_IBI_UPDATED;

        DGBINT("[ INT ] IBI_UPDATED\n");
        g_u32IntOccurredMask |= I3CS_INTSTS_IBI_UPDATED;
    }   
    
    
    if (int_sts & I3CS_INTEN_RX_THLD)
    {
        /* Read-only */
        DGBINT("[ INT ] INTSTS_RX_THLD\n");        
        g_u32IntOccurredMask |= I3CS_INTSTS_RX_THLD;
    }

    if (int_sts & I3CS_INTEN_TRANSFER_ERR)
    {
        I3CS1->INTSTS = I3CS_INTSTS_TRANSFER_ERR;
        
        DGBINT("[ INT ] TRANSFER_ERR\n");
        g_u32IntOccurredMask |= I3CS_INTSTS_TRANSFER_ERR;
    }

    DGBINT("[ INT EXIT ] INTSTS: 0x%08x. Occurred: 0x%08x.\n\n", int_sts, g_u32IntOccurredMask);
    
    /* Clear all interrupt status */
    I3CS1->INTSTS = int_sts;
}

/**
  * @brief  The Power Wake-up IRQ Handler, declared in startup_nuc1264.c.
  */
void PWRWU_IRQHandler(void)
{
    /* Check system power down mode wake-up interrupt flag */
    if (((CLK->PWRCTL) & CLK_PWRCTL_PDWKIF_Msk) != 0UL)
    {
        /* Clear system power down wake-up interrupt flag */
        CLK->PWRCTL |= CLK_PWRCTL_PDWKIF_Msk;
        printf("\n[ System is woken up to normal mode ]\n\n");
    }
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

    /*---------------------------------------------------------------------------------------------------------*/
    /* Initialization for sample code                                                                          */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Enable peripheral clock */
    CLK_EnableModuleClock(I3CS1_MODULE);

    /* Set multi-function pins for I3CS1 pin */
    SET_I3CS1_SCL_PA3();
    SET_I3CS1_SDA_PA2();
}

void UART_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init UART                                                                                               */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Reset UART module */
    SYS_ResetModule(UART0_RST);

    /* Configure UART0 and set UART0 Baudrate */
    UART_Open(UART0, 115200);
}
																
/*---------------------------------------------------------------------------------------------------------*/
/*  MAIN function                                                                                          */
/*---------------------------------------------------------------------------------------------------------*/
int main(void)
{
    uint16_t    i, u16Len;
    uint8_t     *pu8Data, u8TID;
    uint32_t    u32ActiveIntMask;
    int32_t     iErrCode = I3CS_STS_NO_ERR;

    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Init System, peripheral clock and multi-function I/O */
    SYS_Init();

    /* Init UART0 for printf */
    UART_Init();
    
    printf("\n\nCPU @ %d Hz\n", SystemCoreClock);
    printf("+----------------------------------------+\n");
    printf("|    I3C1 Slave Read/Write Sample Code   |\n");
    printf("|        - One Slave Address only        |\n");
    printf("+----------------------------------------+\n\n");

    /* Enable power wake-up interrupt */
    CLK->PWRCTL |= CLK_PWRCTL_PDWKIEN_Msk;
    NVIC_EnableIRQ(PWRWU_IRQn);

    /* Reset I3CS1 module */
    SYS_ResetModule(I3CS1_RST);

    /* Initial I3CS1 default settings */
    I3CS1->SLVMID = I3CS1_MID;
    I3CS1->SLVPID = I3CS1_PID;
    I3CS_Open(I3CS1, I3CS1_SA, I3CS_SUPPORT_ENTDAA);
    
    /* Enable I3CS0 interrupts */
    g_u32IntSelMask = (I3CS_INTEN_RESPQ_READY | I3CS_INTEN_CCC_UPDATED | I3CS_INTEN_DA_ASSIGNED |
                        I3CS_INTEN_TRANSFER_ERR | I3CS_INTEN_READ_REQUEST |
                        I3CS_INTEN_IBI_UPDATED | I3CS_INTSTS_EXTCMD_FINISHED);
    I3CS_ENABLE_INT(I3CS1, g_u32IntSelMask);
    NVIC_EnableIRQ(I3CS1_IRQn);

    /* Enable I3CS1 controller */
    I3CS_Enable(I3CS1);

    printf("# I3C1 Slave settings:\n");
    printf("    - SDA on PA.2\n");
    printf("    - SCL on PA.3\n");
    printf("    - I2C Static Address 0x%02x\n", I3CS1_SA);
    printf("    - RespQ interrupt threshold %d\n", (uint32_t)(I3CS_GET_RESPQ_THLD(I3CS1) + 1));
    printf("    - The first operation of the I3CS enable bit requires at least bus SCLx4 to become active\n");
    printf("# An I3C Master can write N-bytes data to Slave,\n");
    printf("  then perform a read request to receive the N-bytes data from Slave.\n");
    printf("    - The write data should be equal to the received data\n");
    printf("# User can hit [I] : Perform In-Band Interrupt Request \n");
    printf("#              [P] : Enter to Power Down Mode \n");
    printf("\n");
     
     
    while (1)
    {
        /* Parsing interrupt occurred events */
        while (g_u32IntOccurredMask != 0)
        {
            u32ActiveIntMask = g_u32IntOccurredMask;
            g_u32IntOccurredMask = 0;

            if (u32ActiveIntMask & I3CS_INTSTS_RESPQ_READY)
            {
                /* Process Rx Response */

                if (g_u32RespStatus == I3CS_STS_NO_ERR)
                {
                    /* Response no error */
                    
                    /* Master write request */

                    /* Forced queue number-0 */
                    u16Len = I3CS_GET_RESP_DATA_LEN(g_RespQ[0]);
                    printf("Slave receives %d-bytes:\n\thex: ", u16Len);
                    
                    /* Read Rx data from data port */
                    for (i=0; i<((u16Len+3)/4); i++)
                        g_RxBuf[i] = I3CS1->TXRXDAT;
                    pu8Data = (uint8_t *)(&g_RxBuf[0]);
                    for (i=0; i<u16Len; i++)
                        printf("%02x ", pu8Data[i]);
                    printf("\n\n");

                    /* Set CmdQ and response data for a Master read request */
                    u8TID = 0; // Forced to use Extended Command 0
                    memcpy((uint8_t *)(&g_TxBuf[0]), (uint8_t *)(&g_RxBuf[0]), u16Len);                    
                    iErrCode = I3CS_SetCmdQueueAndData(I3CS1, u8TID, (uint32_t *)&g_TxBuf[0], u16Len);
                    if (iErrCode != I3CS_STS_NO_ERR)
                    {
                        printf("\tSet TX data error, %d.\n\n", iErrCode);
                    }
                    else
                    {
                        printf("[ Set TX %d-bytes and TID %d for Master read request ]\n\n", u16Len, u8TID);
                    }
                }
                else
                {
                    /* Response has error */

                    I3CS_ProcessRespError(I3CS1, g_u32RespStatus);
                }

                g_u32RespStatus = I3CS_STS_NO_ERR;
            }
            else
            {
                /* Process others interrupt event */

                I3CS_ProcessNoneRespInt(I3CS1, u32ActiveIntMask);
            }
        }
        
        PollingUARTCommand();
    }
}
