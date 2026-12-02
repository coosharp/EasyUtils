cmake_minimum_required(VERSION 3.10)

project(u_i2c C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(U_I2C_SOURCES
    u_i2c.c
)

set(U_I2C_HEADERS
    u_i2c.h
)

add_library(ui2c_lib STATIC ${U_I2C_SOURCES})

target_include_directories(ui2c_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(ui2c_lib PROPERTIES
    PUBLIC_HEADER "${U_I2C_HEADERS}"
    VERSION 1.0.0
    SOVERSION 1
)

add_executable(i2c_test test.c)
target_link_libraries(i2c_test PRIVATE ui2c_lib)

install(TARGETS ui2c_lib
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(TARGETS i2c_test
    RUNTIME DESTINATION bin
)
