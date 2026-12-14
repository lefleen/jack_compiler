cmake_minimum_required(VERSION 3.20) 

project(jack_compiler)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(DIR_WITH_HEADERS_FILES ${CMAKE_CURRENT_LIST_DIR}/includes)

add_subdirectory(src)

target_include_directories(jack_compiler PUBLIC ${DIR_WITH_HEADERS_FILES})
