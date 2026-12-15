cmake_minimum_required(VERSION 3.10)

project(u_lcd C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(U_LCD_SOURCES
    u_lcd.c
)

set(U_LCD_HEADERS
    u_lcd.h
)

add_library(ulcd_lib STATIC ${U_LCD_SOURCES})

target_include_directories(ulcd_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(ulcd_lib PROPERTIES
    PUBLIC_HEADER "${U_LCD_HEADERS}"
    VERSION 1.0.0
    SOVERSION 1
)

add_executable(lcd_test test.c)
target_link_libraries(lcd_test PRIVATE ulcd_lib)

install(TARGETS ulcd_lib
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(TARGETS lcd_test
    RUNTIME DESTINATION bin
)
