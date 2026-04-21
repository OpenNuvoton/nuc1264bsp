set(LIB_SRC
    hdiv.c
    led_control.c
    led_gen2_control.c
    pdma_config.c
)

add_library(LlsiYcableLib ${LIB_SRC})

target_include_directories(LlsiYcableLib PUBLIC ${CMAKE_CURRENT_LIST_DIR})
