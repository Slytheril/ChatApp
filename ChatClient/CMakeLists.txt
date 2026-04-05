project(ChatClient CXX)

cmake_minimum_required(VERSION 3.10.0)

add_executable(ChatClient ./main.cpp ./ChatClient.cpp)

target_include_directories(ChatClient PUBLIC ../common)