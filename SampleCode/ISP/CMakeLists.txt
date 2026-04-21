
create_project_no_startup(ISP_I2C  ${STARTUP}
    ${CMAKE_CURRENT_LIST_DIR}/ISP_I2C/main.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_I2C/fmc_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_I2C/isp_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_I2C/targetdev.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_I2C/i2c_transfer.c
)
create_project_no_startup(ISP_RS485 ${STARTUP}
    ${CMAKE_CURRENT_LIST_DIR}/ISP_RS485/main.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_RS485/fmc_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_RS485/isp_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_RS485/targetdev.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_RS485/uart_transfer.c
)
create_project_no_startup(ISP_SPI ${STARTUP}
    ${CMAKE_CURRENT_LIST_DIR}/ISP_SPI/main.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_SPI/fmc_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_SPI/isp_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_SPI/targetdev.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_SPI/spi_transfer.c
)
create_project_no_startup(ISP_UART  ${STARTUP}
    ${CMAKE_CURRENT_LIST_DIR}/ISP_UART/main.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_UART/fmc_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_UART/isp_user.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_UART/targetdev.c
    ${CMAKE_CURRENT_LIST_DIR}/ISP_UART/uart_transfer.c
)
