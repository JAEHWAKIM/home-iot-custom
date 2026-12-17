cmake_minimum_required(VERSION 3.16)

project(home_iot_custom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(homeiot_protocol src/hex_bytes.cpp)
target_include_directories(homeiot_protocol PUBLIC include)

add_executable(iot485analyzer src/iot485analyzer.cpp)
target_link_libraries(iot485analyzer PRIVATE homeiot_protocol)

add_executable(homeiotapp src/homeiotapp.cpp)

include(CTest)
if(BUILD_TESTING)
    add_executable(hex_bytes_test tests/hex_bytes_test.cpp)
    target_link_libraries(hex_bytes_test PRIVATE homeiot_protocol)
    add_test(NAME hex_bytes_test COMMAND hex_bytes_test)
endif()
