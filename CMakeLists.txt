project(ChatApp CXX)

cmake_minimum_required(VERSION 3.10.0)

if( ${BUILD} STREQUAL "server" )
	add_subdirectory(ChatServer)
elseif( ${BUILD} STREQUAL "client" )
	add_subdirectory(ChatClient)
else()
    add_subdirectory(ChatServer)
    add_subdirectory(ChatClient)
endif()