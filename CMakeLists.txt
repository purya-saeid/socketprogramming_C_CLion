cmake_minimum_required(VERSION 4.0)
project(socketprogramming_C_CLion C)

set(CMAKE_C_STANDARD 99)

add_executable(socketprogramming_C_CLion main.c)

target_link_libraries(socketprogramming_C_CLion ws2_32)

# Define Windows version macro for getaddrinfo/inet_pton
target_compile_definitions(socketprogramming_C_CLion PRIVATE _WIN32_WINNT=0x0601)