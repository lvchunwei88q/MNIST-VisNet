cmake_minimum_required(VERSION 3.25)

project(MNIST-VisNet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(mnist_server src/main.cpp)

# Third-party libraries
target_include_directories(mnist_server PRIVATE third_party)

target_compile_definitions(mnist_server PRIVATE
    CPPHTTPLIB_THREAD_POOL_COUNT=4
    $<$<CXX_COMPILER_ID:MSVC>:_CRT_SECURE_NO_WARNINGS>
)

if(MSVC)
    target_compile_options(mnist_server PRIVATE /W4 /permissive- /utf-8 /EHsc)
else()
    target_compile_options(mnist_server PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    target_link_libraries(mnist_server PRIVATE ws2_32)
endif()