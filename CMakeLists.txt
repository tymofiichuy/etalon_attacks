cmake_minimum_required(VERSION 3.10)
project(etalon_attacks)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCE_DIR ${CMAKE_SOURCE_DIR}/src)
set(MAIN_DIR ${CMAKE_SOURCE_DIR}/main)

set(SOURCES
    ${SOURCE_DIR}/message.cpp
    ${SOURCE_DIR}/random_search.cpp
    ${SOURCE_DIR}/birthday_attack.cpp
)

find_package(cryptopp CONFIG REQUIRED)

add_executable(attack ${MAIN_DIR}/attack.cpp ${SOURCES})

target_include_directories(attack PUBLIC ${SOURCE_DIR})
target_link_libraries(attack PUBLIC cryptopp::cryptopp)