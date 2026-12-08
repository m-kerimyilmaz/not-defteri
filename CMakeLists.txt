cmake_minimum_required(VERSION 3.20)
project(NotDefteri LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(NotDefteri src/main.cpp src/Ogrenci.cpp)
target_include_directories(NotDefteri PRIVATE include)

if(MSVC)
    target_compile_options(NotDefteri PRIVATE /W4 /utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(NotDefteri PRIVATE -Wall -Wextra)
endif()
