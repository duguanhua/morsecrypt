cmake_minimum_required(VERSION 3.16)
project(morsecrypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(morsecrypt
    src/morse_encryptor.cpp
)
target_include_directories(morsecrypt PUBLIC include)

add_executable(morsecrypt_demo examples/main.cpp)
target_link_libraries(morsecrypt_demo PRIVATE morsecrypt)