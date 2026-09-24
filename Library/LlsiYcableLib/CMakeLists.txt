set(LIB_SRC
    hdiv.c
    led_control.c
    led_gen2_control.c
)

add_library(LlsiYcableLib ${LIB_SRC})

target_include_directories(LlsiYcableLib PUBLIC ${CMAKE_CURRENT_LIST_DIR})
target_link_libraries(LlsiYcableLib PUBLIC standard_driver)
