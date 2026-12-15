cmake_minimum_required(VERSION 3.16)
project(bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

file(GLOB_RECURSE BOOKSTORE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(code ${BOOKSTORE_SOURCES})

target_include_directories(code PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_compile_options(code PRIVATE -Wall -Wextra)

set_target_properties(code PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)
