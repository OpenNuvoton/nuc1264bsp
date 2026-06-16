create_project(RegBased_ADC_BandGap ${CMAKE_CURRENT_LIST_DIR}/ADC_BandGap/main.c)
create_project(RegBased_ADC_ContinuousScanMode ${CMAKE_CURRENT_LIST_DIR}/ADC_ContinuousScanMode/main.c)
create_project(RegBased_ADC_PDMA_SingleCycleScanMode ${CMAKE_CURRENT_LIST_DIR}/ADC_PDMA_SingleCycleScanMode/main.c)
create_project(RegBased_ADC_PwmTrigger ${CMAKE_CURRENT_LIST_DIR}/ADC_PwmTrigger/main.c)
create_project(RegBased_ADC_ResultMonitor ${CMAKE_CURRENT_LIST_DIR}/ADC_ResultMonitor/main.c)
create_project(RegBased_ADC_SingleCycleScanMode ${CMAKE_CURRENT_LIST_DIR}/ADC_SingleCycleScanMode/main.c)
create_project(RegBased_ADC_SingleMode ${CMAKE_CURRENT_LIST_DIR}/ADC_SingleMode/main.c)

create_project(RegBased_BPWM_Capture ${CMAKE_CURRENT_LIST_DIR}/BPWM_Capture/main.c)
create_project(RegBased_BPWM_DoubleBuffer_PeriodLoadingMode ${CMAKE_CURRENT_LIST_DIR}/BPWM_DoubleBuffer_PeriodLoadingMode/main.c)
create_project(RegBased_BPWM_DutySwitch ${CMAKE_CURRENT_LIST_DIR}/BPWM_DutySwitch/main.c)
create_project(RegBased_BPWM_OutputWaveform ${CMAKE_CURRENT_LIST_DIR}/BPWM_OutputWaveform/main.c)
create_project(RegBased_BPWM_SyncStart ${CMAKE_CURRENT_LIST_DIR}/BPWM_SyncStart/main.c)

create_project(RegBased_CRC_CCITT ${CMAKE_CURRENT_LIST_DIR}/CRC_CCITT/main.c)
create_project(RegBased_CRC_CRC32 ${CMAKE_CURRENT_LIST_DIR}/CRC_CRC32/main.c)
create_project(RegBased_CRC_CRC8 ${CMAKE_CURRENT_LIST_DIR}/CRC_CRC8/main.c)

create_project(RegBased_FMC_ExeInSRAM ${CMAKE_CURRENT_LIST_DIR}/FMC_ExeInSRAM/main.c)

create_project(RegBased_FMC_IAP_LDROM ${CMAKE_CURRENT_LIST_DIR}/FMC_IAP/main_LD.c)
set(_regbased_fmc_iap_ldrom_bin "${CMAKE_CURRENT_BINARY_DIR}/RegBased_FMC_IAP_LDROM.bin")
if(C_COMPILER_ID STREQUAL GCC)
    add_custom_command(
        OUTPUT ${_regbased_fmc_iap_ldrom_bin}
        COMMAND ${ARM_OBJCOPY} -O binary $<TARGET_FILE:RegBased_FMC_IAP_LDROM> ${_regbased_fmc_iap_ldrom_bin}
        DEPENDS RegBased_FMC_IAP_LDROM
        VERBATIM
    )
elseif(C_COMPILER_ID STREQUAL ARMCLANG)
    add_custom_command(
        OUTPUT ${_regbased_fmc_iap_ldrom_bin}
        COMMAND ${ARM_FROMELF} --bin --output ${_regbased_fmc_iap_ldrom_bin} $<TARGET_FILE:RegBased_FMC_IAP_LDROM>
        DEPENDS RegBased_FMC_IAP_LDROM
        VERBATIM
    )
endif()

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/regbased_fmc_iap_ap_image.S"
"    .section _image,\"ax\"
    .global loaderImageBase
    .global loaderImageLimit
    .align 4
loaderImageBase:
    .incbin \"${_regbased_fmc_iap_ldrom_bin}\"
loaderImageLimit:
")
create_project(RegBased_FMC_IAP_APROM
    ${CMAKE_CURRENT_LIST_DIR}/FMC_IAP/main.c
    ${CMAKE_CURRENT_BINARY_DIR}/regbased_fmc_iap_ap_image.S
)
set_property(SOURCE ${CMAKE_CURRENT_BINARY_DIR}/regbased_fmc_iap_ap_image.S
    APPEND PROPERTY OBJECT_DEPENDS ${_regbased_fmc_iap_ldrom_bin}
)

create_project(RegBased_FMC_MultiBoot ${CMAKE_CURRENT_LIST_DIR}/FMC_MultiBoot/main.c)
create_project(RegBased_FMC_RW ${CMAKE_CURRENT_LIST_DIR}/FMC_RW/main.c)
create_project(RegBased_FMC_SPROM ${CMAKE_CURRENT_LIST_DIR}/FMC_SPROM/main.c ${CMAKE_CURRENT_LIST_DIR}/FMC_SPROM/SPROM.c)

create_project(RegBased_GPIO_EINTAndDebounce ${CMAKE_CURRENT_LIST_DIR}/GPIO_EINTAndDebounce/main.c)
create_project(RegBased_GPIO_INT ${CMAKE_CURRENT_LIST_DIR}/GPIO_INT/main.c)
create_project(RegBased_GPIO_OutputInput ${CMAKE_CURRENT_LIST_DIR}/GPIO_OutputInput/main.c)
create_project(RegBased_GPIO_PowerDown ${CMAKE_CURRENT_LIST_DIR}/GPIO_PowerDown/main.c)

create_project(RegBased_I2C_EEPROM ${CMAKE_CURRENT_LIST_DIR}/I2C_EEPROM/main.c)
create_project(RegBased_I2C_GCMode_Master ${CMAKE_CURRENT_LIST_DIR}/I2C_GCMode_Master/main.c)
create_project(RegBased_I2C_GCMode_Slave ${CMAKE_CURRENT_LIST_DIR}/I2C_GCMode_Slave/main.c)
create_project(RegBased_I2C_Loopback ${CMAKE_CURRENT_LIST_DIR}/I2C_Loopback/main.c)
create_project(RegBased_I2C_Loopback_10bit ${CMAKE_CURRENT_LIST_DIR}/I2C_Loopback_10bit/main.c)
create_project(RegBased_I2C_Master ${CMAKE_CURRENT_LIST_DIR}/I2C_Master/main.c)
create_project(RegBased_I2C_Master_PDMA ${CMAKE_CURRENT_LIST_DIR}/I2C_Master_PDMA/main.c)
create_project(RegBased_I2C_Slave ${CMAKE_CURRENT_LIST_DIR}/I2C_Slave/main.c)
create_project(RegBased_I2C_Slave_PDMA ${CMAKE_CURRENT_LIST_DIR}/I2C_Slave_PDMA/main.c)
create_project(RegBased_I2C_SMBUS ${CMAKE_CURRENT_LIST_DIR}/I2C_SMBUS/main.c)
create_project(RegBased_I2C_Wakeup_Slave ${CMAKE_CURRENT_LIST_DIR}/I2C_Wakeup_Slave/main.c)

create_project(RegBased_I2S_Master ${CMAKE_CURRENT_LIST_DIR}/I2S_Master/main.c)
create_project(RegBased_I2S_PDMA_NAU8822 ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_NAU8822/main.c)
create_project(RegBased_I2S_PDMA_Play ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_Play/main.c)
create_project(RegBased_I2S_PDMA_PlayRecord ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_PlayRecord/main.c)
create_project(RegBased_I2S_PDMA_Record ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_Record/main.c)
create_project(RegBased_I2S_Slave ${CMAKE_CURRENT_LIST_DIR}/I2S_Slave/main.c)

create_project(RegBased_LLSI_Marquee ${CMAKE_CURRENT_LIST_DIR}/LLSI_Marquee/main.c)
create_project(RegBased_LLSI_PDMA_Marquee ${CMAKE_CURRENT_LIST_DIR}/LLSI_PDMA_Marquee/main.c)

create_project(RegBased_PDMA ${CMAKE_CURRENT_LIST_DIR}/PDMA/main.c)
create_project(RegBased_PDMA_Scatter_Gather ${CMAKE_CURRENT_LIST_DIR}/PDMA_Scatter_Gather/main.c)
create_project(RegBased_PDMA_ScatterGather_PingPongBuffer ${CMAKE_CURRENT_LIST_DIR}/PDMA_ScatterGather_PingPongBuffer/main.c)

create_project(RegBased_SPI_Loopback ${CMAKE_CURRENT_LIST_DIR}/SPI_Loopback/main.c)
create_project(RegBased_SPI_MasterFIFOMode ${CMAKE_CURRENT_LIST_DIR}/SPI_MasterFIFOMode/main.c)
create_project(RegBased_SPI_Mux_Flash_Master1 ${CMAKE_CURRENT_LIST_DIR}/SPI_Mux/SPI_Flash_Master1/main.c)
create_project(RegBased_SPI_Mux_Flash_Master2 ${CMAKE_CURRENT_LIST_DIR}/SPI_Mux/SPI_Flash_Master2/main.c)
create_project(RegBased_SPI_PDMA_LoopTest ${CMAKE_CURRENT_LIST_DIR}/SPI_PDMA_LoopTest/main.c)
create_project(RegBased_SPI_SlaveFIFOMode ${CMAKE_CURRENT_LIST_DIR}/SPI_SlaveFIFOMode/main.c)

create_project(RegBased_SYS_BODWakeup ${CMAKE_CURRENT_LIST_DIR}/SYS_BODWakeup/main.c)
create_project(RegBased_SYS_ClockOutput ${CMAKE_CURRENT_LIST_DIR}/SYS_ClockOutput/main.c)
create_project(RegBased_SYS_PowerDown_MinCurrent ${CMAKE_CURRENT_LIST_DIR}/SYS_PowerDown_MinCurrent/main.c)

create_project(RegBased_TIMER_CaptureCounter ${CMAKE_CURRENT_LIST_DIR}/TIMER_CaptureCounter/main.c)
create_project(RegBased_TIMER_EventCounter ${CMAKE_CURRENT_LIST_DIR}/TIMER_EventCounter/main.c)
create_project(RegBased_TIMER_PeriodicINT ${CMAKE_CURRENT_LIST_DIR}/TIMER_PeriodicINT/main.c)
create_project(RegBased_TIMER_TimeoutWakeup ${CMAKE_CURRENT_LIST_DIR}/TIMER_TimeoutWakeup/main.c)

create_project(RegBased_UART_AutoBaudRate ${CMAKE_CURRENT_LIST_DIR}/UART_AutoBaudRate/main.c)
create_project(RegBased_UART_Autoflow ${CMAKE_CURRENT_LIST_DIR}/UART_Autoflow/main.c)
create_project(RegBased_UART_IrDA ${CMAKE_CURRENT_LIST_DIR}/UART_IrDA/main.c)
create_project(RegBased_UART_PDMA ${CMAKE_CURRENT_LIST_DIR}/UART_PDMA/main.c)
create_project(RegBased_UART_RS485 ${CMAKE_CURRENT_LIST_DIR}/UART_RS485/main.c)
create_project(RegBased_UART_TxRxFunction ${CMAKE_CURRENT_LIST_DIR}/UART_TxRxFunction/main.c)
create_project(RegBased_UART_Wakeup ${CMAKE_CURRENT_LIST_DIR}/UART_Wakeup/main.c)

create_project(RegBased_WDT_TimeoutWakeupAndReset ${CMAKE_CURRENT_LIST_DIR}/WDT_TimeoutWakeupAndReset/main.c)
create_project(RegBased_WWDT_CompareINT ${CMAKE_CURRENT_LIST_DIR}/WWDT_CompareINT/main.c)
