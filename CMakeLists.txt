cmake_minimum_required(VERSION 3.20)
project(NotDefteri LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    add_compile_options(-Wall -Wextra)
endif()

add_library(cekirdek
    src/HashTablosu.cpp
    src/Ogrenci.cpp
    src/Degerlendirme.cpp
    src/Sinav.cpp
    src/Odev.cpp
    src/Proje.cpp
    src/DersTanimi.cpp
    src/DersKaydi.cpp
    src/HarfNotu.cpp
    src/Karne.cpp
    src/NotDefteri.cpp
)
target_include_directories(cekirdek PUBLIC include)

add_executable(NotDefteri src/main.cpp)
target_link_libraries(NotDefteri PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME testler COMMAND testler)
