project(ChatServer CXX)

cmake_minimum_required(VERSION 3.10.0)

add_executable(ChatServer ./main.cpp ./ConnectionHandler.cpp ./LoginSystem.cpp ./ChatServer.cpp)

target_include_directories(ChatServer PUBLIC ../common)