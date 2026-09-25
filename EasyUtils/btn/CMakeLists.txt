cmake_minimum_required(VERSION 3.10)

project(u_btn C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(U_BTN_SOURCES
    u_btn.c
)

set(U_BTN_HEADERS
    u_btn.h
)

add_library(ubtn_lib STATIC ${U_BTN_SOURCES})

target_include_directories(ubtn_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(ubtn_lib PROPERTIES
    PUBLIC_HEADER "${U_BTN_HEADERS}"
    VERSION 1.0.0
    SOVERSION 1
)

add_executable(btn_test test.c)
target_link_libraries(btn_test PRIVATE ubtn_lib)

install(TARGETS ubtn_lib
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(TARGETS btn_test
    RUNTIME DESTINATION bin
)
