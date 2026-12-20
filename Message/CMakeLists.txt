cmake_minimum_required(VERSION 4.1)
project(Message)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED COMPONENTS Crypto)

add_library(Message STATIC
        Message.cpp
        Message.h
)

target_include_directories(Message PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Message PRIVATE
        OpenSSL::Crypto)
