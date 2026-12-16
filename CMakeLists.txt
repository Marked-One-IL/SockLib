cmake_minimum_required(VERSION 3.20)
project(SockLib LANGUAGES CXX)

# Zed IDE compatibility.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(SockLib STATIC
 "src/Exception.cpp"
 "src/Helper.cpp"
 "src/Server.cpp"
 "src/Sock.cpp")

target_include_directories(SockLib PUBLIC include/)
target_compile_features(SockLib PUBLIC cxx_std_20)
if(WIN32)
    target_link_libraries(SockLib PRIVATE ws2_32)
endif()

enable_testing()
add_executable(Tests tests/main.cpp)
target_link_libraries(Tests PRIVATE SockLib)
add_test(NAME Tests COMMAND Tests)