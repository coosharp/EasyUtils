cmake_minimum_required(VERSION 3.10)

project(u_fifo C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(U_FIFO_SOURCES
    u_fifo.c
)

set(U_FIFO_HEADERS
    u_fifo.h
)

add_library(ufifo_lib STATIC ${U_FIFO_SOURCES})

target_include_directories(ufifo_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(ufifo_lib PROPERTIES
    PUBLIC_HEADER "${U_FIFO_HEADERS}"
    VERSION 1.0.0
    SOVERSION 1
)

add_executable(fifo_test test.c)
target_link_libraries(fifo_test PRIVATE ufifo_lib)

install(TARGETS ufifo_lib
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(TARGETS fifo_test
    RUNTIME DESTINATION bin
)
