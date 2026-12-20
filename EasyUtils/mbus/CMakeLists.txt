cmake_minimum_required(VERSION 3.10)

project(u_mbus C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(U_MBUS_SOURCES
    u_mbus.c
)

set(U_MBUS_HEADERS
    u_mbus.h
)

add_library(umbus_lib STATIC ${U_MBUS_SOURCES})

target_include_directories(umbus_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(umbus_lib PROPERTIES
    PUBLIC_HEADER "${U_MBUS_HEADERS}"
    VERSION 1.0.0
    SOVERSION 1
)

add_executable(mbus_test test.c)
target_link_libraries(mbus_test PRIVATE umbus_lib)

install(TARGETS umbus_lib
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(TARGETS mbus_test
    RUNTIME DESTINATION bin
)
