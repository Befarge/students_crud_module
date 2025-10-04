cmake_minimum_required(VERSION 3.10)

project(st_crud)

set(SOURCE_EXE src/main.c)

set(SOURCE_LIB lib/st_crud.c)	

include_directories(include)		

add_library(dynst SHARED ${SOURCE_LIB})

add_executable(app ${SOURCE_EXE})

target_link_libraries(app dynst)