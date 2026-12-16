cmake_minimum_required(VERSION 3.16)
project(MagicalCastle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(src The_Journy_To_The_Magical_Castle)
add_library(castle_core
    ${src}/Character.cpp
    ${src}/Human.cpp
    ${src}/Interactable.cpp
    ${src}/Item.cpp
    ${src}/LootTable.cpp
    ${src}/Monster.cpp
    ${src}/Pet.cpp
    ${src}/Potion.cpp
    ${src}/Skill.cpp
    ${src}/Sword.cpp
    ${src}/World.cpp
)
target_include_directories(castle_core PUBLIC ${src})

add_executable(castle ${src}/main.cpp)
target_link_libraries(castle PRIVATE castle_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(castle_tests tests/game_tests.cpp)
    target_link_libraries(castle_tests PRIVATE castle_core)
    add_test(NAME game_rules COMMAND castle_tests)
endif()
