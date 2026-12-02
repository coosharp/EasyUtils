cmake_minimum_required(VERSION 3.10)

project(u_tft C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(U_TFT_SOURCES
    u_tft.c
)

set(U_TFT_HEADERS
    u_tft.h
)

add_library(utft_lib STATIC ${U_TFT_SOURCES})

target_include_directories(utft_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(utft_lib PROPERTIES
    PUBLIC_HEADER "${U_TFT_HEADERS}"
    VERSION 1.0.0
    SOVERSION 1
)

add_executable(tft_test test.c)
target_link_libraries(tft_test PRIVATE utft_lib)

install(TARGETS utft_lib
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(TARGETS tft_test
    RUNTIME DESTINATION bin
)
