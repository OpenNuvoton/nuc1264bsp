create_project(ADC_BandGap ${CMAKE_CURRENT_LIST_DIR}/ADC_BandGap/main.c)
create_project(ADC_ContinuousScanMode ${CMAKE_CURRENT_LIST_DIR}/ADC_ContinuousScanMode/main.c)
create_project(ADC_PDMA_SingleCycleScanMode ${CMAKE_CURRENT_LIST_DIR}/ADC_PDMA_SingleCycleScanMode/main.c)
create_project(ADC_PwmTrigger ${CMAKE_CURRENT_LIST_DIR}/ADC_PwmTrigger/main.c)
create_project(ADC_ResultMonitor ${CMAKE_CURRENT_LIST_DIR}/ADC_ResultMonitor/main.c)
create_project(ADC_SingleCycleScanMode ${CMAKE_CURRENT_LIST_DIR}/ADC_SingleCycleScanMode/main.c)
create_project(ADC_SingleMode ${CMAKE_CURRENT_LIST_DIR}/ADC_SingleMode/main.c)

create_project(BPWM_Capture ${CMAKE_CURRENT_LIST_DIR}/BPWM_Capture/main.c)
create_project(BPWM_DoubleBuffer_PeriodLoadingMode ${CMAKE_CURRENT_LIST_DIR}/BPWM_DoubleBuffer_PeriodLoadingMode/main.c)
create_project(BPWM_DutySwitch ${CMAKE_CURRENT_LIST_DIR}/BPWM_DutySwitch/main.c)
create_project(BPWM_OutputWaveform ${CMAKE_CURRENT_LIST_DIR}/BPWM_OutputWaveform/main.c)
create_project(BPWM_SyncStart ${CMAKE_CURRENT_LIST_DIR}/BPWM_SyncStart/main.c)

# create_project(CLK_ClockDetector ${CMAKE_CURRENT_LIST_DIR}/CLK_ClockDetector/main.c)  # Missing sample code

create_project(CRC_CCITT ${CMAKE_CURRENT_LIST_DIR}/CRC_CCITT/main.c)
create_project(CRC_CRC32 ${CMAKE_CURRENT_LIST_DIR}/CRC_CRC32/main.c)
create_project(CRC_CRC8 ${CMAKE_CURRENT_LIST_DIR}/CRC_CRC8/main.c)

create_project(FMC_ExeInSRAM ${CMAKE_CURRENT_LIST_DIR}/FMC_ExeInSRAM/main.c ${CMAKE_CURRENT_LIST_DIR}/FMC_ExeInSRAM/exeinsram.c)

create_project(FMC_IAP_LDROM ${CMAKE_CURRENT_LIST_DIR}/FMC_IAP/ldrom_main.c)

set(_ldrom_bin "${CMAKE_BINARY_DIR}/FMC_IAP_LDROM.bin")
if(C_COMPILER_ID STREQUAL GCC)
    add_custom_command(
        OUTPUT  ${_ldrom_bin}
        COMMAND ${ARM_OBJCOPY} -O binary $<TARGET_FILE:FMC_IAP_LDROM> ${_ldrom_bin}
        DEPENDS FMC_IAP_LDROM
        VERBATIM
    )
elseif(C_COMPILER_ID STREQUAL ARMCLANG)
    add_custom_command(
        OUTPUT  ${_ldrom_bin}
        COMMAND ${ARM_FROMELF} --bin --output ${_ldrom_bin} $<TARGET_FILE:FMC_IAP_LDROM>
        DEPENDS FMC_IAP_LDROM
        VERBATIM
    )
endif()

create_project(FMC_IAP_APROM ${CMAKE_CURRENT_LIST_DIR}/FMC_IAP/aprom_main.c ${CMAKE_CURRENT_LIST_DIR}/FMC_IAP/ap_image.S)
set_property(SOURCE ${CMAKE_CURRENT_LIST_DIR}/FMC_IAP/ap_image.S
    APPEND PROPERTY OBJECT_DEPENDS ${_ldrom_bin}
)
create_project(FMC_RW ${CMAKE_CURRENT_LIST_DIR}/FMC_RW/main.c)
create_project(FMC_SPROM ${CMAKE_CURRENT_LIST_DIR}/FMC_SPROM/main.c ${CMAKE_CURRENT_LIST_DIR}/FMC_SPROM/SPROM.c)

create_project(GPIO_EINTAndDebounce ${CMAKE_CURRENT_LIST_DIR}/GPIO_EINTAndDebounce/main.c)

# create_project(GPIO_EINTTriggerPWM ${CMAKE_CURRENT_LIST_DIR}/GPIO_EINTTriggerPWM/main.c)
create_project(GPIO_INT ${CMAKE_CURRENT_LIST_DIR}/GPIO_INT/main.c)
create_project(GPIO_OutputInput ${CMAKE_CURRENT_LIST_DIR}/GPIO_OutputInput/main.c)
create_project(GPIO_PowerDown ${CMAKE_CURRENT_LIST_DIR}/GPIO_PowerDown/main.c)

create_project(I2C_EEPROM ${CMAKE_CURRENT_LIST_DIR}/I2C_EEPROM/main.c)
create_project(I2C_GCMode ${CMAKE_CURRENT_LIST_DIR}/I2C_GCMode/main.c)
create_project(I2C_Loopback ${CMAKE_CURRENT_LIST_DIR}/I2C_Loopback/main.c)
create_project(I2C_Loopback_10bit ${CMAKE_CURRENT_LIST_DIR}/I2C_Loopback_10bit/main.c)
create_project(I2C_Master ${CMAKE_CURRENT_LIST_DIR}/I2C_Master/main.c)
create_project(I2C_Master_PDMA ${CMAKE_CURRENT_LIST_DIR}/I2C_Master_PDMA/main.c)
create_project(I2C_MultiBytes_Master ${CMAKE_CURRENT_LIST_DIR}/I2C_MultiBytes_Master/main.c)
create_project(I2C_SingleByte_Master ${CMAKE_CURRENT_LIST_DIR}/I2C_SingleByte_Master/main.c)
create_project(I2C_Slave ${CMAKE_CURRENT_LIST_DIR}/I2C_Slave/main.c)
create_project(I2C_Slave_PDMA ${CMAKE_CURRENT_LIST_DIR}/I2C_Slave_PDMA/main.c)
create_project(I2C_SMBUS ${CMAKE_CURRENT_LIST_DIR}/I2C_SMBUS/main.c)
create_project(I2C_Wakeup_Slave ${CMAKE_CURRENT_LIST_DIR}/I2C_Wakeup_Slave/main.c)

create_project(I2S_Master ${CMAKE_CURRENT_LIST_DIR}/I2S_Master/main.c)
create_project(I2S_PDMA_NAU8822 ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_NAU8822/main.c)
create_project(I2S_PDMA_Play ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_Play/main.c)
create_project(I2S_PDMA_PlayRecord ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_PlayRecord/main.c)
create_project(I2S_PDMA_Record ${CMAKE_CURRENT_LIST_DIR}/I2S_PDMA_Record/main.c)
create_project(I2S_Slave ${CMAKE_CURRENT_LIST_DIR}/I2S_Slave/main.c)

create_project(I3CS_SlaveRW ${CMAKE_CURRENT_LIST_DIR}/I3CS_SlaveRW/main.c)
create_project(I3CS_SlaveRW_PDMA ${CMAKE_CURRENT_LIST_DIR}/I3CS_SlaveRW_PDMA/main.c)
create_project(I3CS_Slave_HotJoin ${CMAKE_CURRENT_LIST_DIR}/I3CS_Slave_HotJoin/main.c)
create_project(I3CS_Slave_IBI ${CMAKE_CURRENT_LIST_DIR}/I3CS_Slave_IBI/main.c)
create_project(I3CS_Slave_Wakeup ${CMAKE_CURRENT_LIST_DIR}/I3CS_Slave_Wakeup/main.c)

create_project(LLSI_Marquee ${CMAKE_CURRENT_LIST_DIR}/LLSI_Marquee/main.c)
create_project(LLSI_PDMA_Marquee ${CMAKE_CURRENT_LIST_DIR}/LLSI_PDMA_Marquee/main.c)
create_project(LLSI_Y_Cable_Control ${CMAKE_CURRENT_LIST_DIR}/LLSI_Y_Cable_Control/main.c)
target_link_libraries(LLSI_Y_Cable_Control LlsiYcableLib)

create_project(PDMA_BasicMode ${CMAKE_CURRENT_LIST_DIR}/PDMA_BasicMode/main.c)
create_project(PDMA_ScatterGather ${CMAKE_CURRENT_LIST_DIR}/PDMA_ScatterGather/main.c)
create_project(PDMA_ScatterGather_PingPongBuffer ${CMAKE_CURRENT_LIST_DIR}/PDMA_ScatterGather_PingPongBuffer/main.c)

create_project(SPI_Loopback ${CMAKE_CURRENT_LIST_DIR}/SPI_Loopback/main.c)
create_project(SPI_MasterFIFOMode ${CMAKE_CURRENT_LIST_DIR}/SPI_MasterFIFOMode/main.c)
create_project(SPI_Mux_Flash_Master1 ${CMAKE_CURRENT_LIST_DIR}/SPI_Mux/SPI_Flash_Master1/main.c)
create_project(SPI_Mux_Flash_Master2 ${CMAKE_CURRENT_LIST_DIR}/SPI_Mux/SPI_Flash_Master2/main.c)
create_project(SPI_PDMA_LoopTest ${CMAKE_CURRENT_LIST_DIR}/SPI_PDMA_LoopTest/main.c)
create_project(SPI_SlaveFIFOMode ${CMAKE_CURRENT_LIST_DIR}/SPI_SlaveFIFOMode/main.c)

create_project(SYS_BODWakeup ${CMAKE_CURRENT_LIST_DIR}/SYS_BODWakeup/main.c)
# create_project(SYS_PLLClockOutput ${CMAKE_CURRENT_LIST_DIR}/SYS_PLLClockOutput/main.c)  # Missing sample code
create_project(SYS_PowerDown_MinCurrent ${CMAKE_CURRENT_LIST_DIR}/SYS_PowerDown_MinCurrent/main.c)
# create_project(SYS_TrimHIRC ${CMAKE_CURRENT_LIST_DIR}/SYS_TrimHIRC/main.c)  # Missing sample code
# create_project(SYS_VoltageDetector ${CMAKE_CURRENT_LIST_DIR}/SYS_VoltageDetector/main.c)  # Missing sample code

create_project(TIMER_CaptureCounter ${CMAKE_CURRENT_LIST_DIR}/TIMER_CaptureCounter/main.c)
create_project(TIMER_Delay ${CMAKE_CURRENT_LIST_DIR}/TIMER_Delay/main.c)
create_project(TIMER_EventCounter ${CMAKE_CURRENT_LIST_DIR}/TIMER_EventCounter/main.c)
create_project(TIMER_InterTimerTriggerMode ${CMAKE_CURRENT_LIST_DIR}/TIMER_InterTimerTriggerMode/main.c)
create_project(TIMER_PeriodicINT ${CMAKE_CURRENT_LIST_DIR}/TIMER_PeriodicINT/main.c)
create_project(TIMER_TimeoutWakeup ${CMAKE_CURRENT_LIST_DIR}/TIMER_TimeoutWakeup/main.c)
create_project(TIMER_ToggleOut ${CMAKE_CURRENT_LIST_DIR}/TIMER_ToggleOut/main.c)

# create_project(TS_TemperatureMeasure ${CMAKE_CURRENT_LIST_DIR}/TS_TemperatureMeasure/main.c)  # Missing sample code

create_project(UART_AutoBaudRate ${CMAKE_CURRENT_LIST_DIR}/UART_AutoBaudRate/main.c)
create_project(UART_AutoFlow ${CMAKE_CURRENT_LIST_DIR}/UART_AutoFlow/main.c)
create_project(UART_IrDA ${CMAKE_CURRENT_LIST_DIR}/UART_IrDA/main.c)

# create_project(UART_LIN_Wakeup ${CMAKE_CURRENT_LIST_DIR}/UART_LIN_Wakeup/main.c)
create_project(UART_PDMA ${CMAKE_CURRENT_LIST_DIR}/UART_PDMA/main.c)
create_project(UART_RS485 ${CMAKE_CURRENT_LIST_DIR}/UART_RS485/main.c)
create_project(UART_TxRxFunction ${CMAKE_CURRENT_LIST_DIR}/UART_TxRxFunction/main.c)
create_project(UART_Wakeup ${CMAKE_CURRENT_LIST_DIR}/UART_Wakeup/main.c)

create_project(WDT_TimeoutWakeupAndReset ${CMAKE_CURRENT_LIST_DIR}/WDT_TimeoutWakeupAndReset/main.c)
create_project(WWDT_CompareINT ${CMAKE_CURRENT_LIST_DIR}/WWDT_CompareINT/main.c)
