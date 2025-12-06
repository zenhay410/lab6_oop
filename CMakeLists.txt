cmake_minimum_required(VERSION 3.16)
project(LAB_6_V18)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

file(GLOB GAME_SRC
    src/Game/*.cpp
    src/NPC/*.cpp
    src/Factory/*.cpp
    src/Observers/*.cpp
)

add_executable(LAB_6_V18
    src/main.cpp
    ${GAME_SRC}
)

enable_testing()
find_package(GTest REQUIRED)

add_executable(test_dungeon
    tests/test_dungeon_editor.cpp
    ${GAME_SRC}
)

target_link_libraries(test_dungeon
    GTest::gtest
    GTest::gtest_main
    pthread
)

add_test(NAME DungeonTests COMMAND test_dungeon)

add_custom_target(run
    COMMAND $<TARGET_FILE:LAB_6_V18>
    DEPENDS LAB_6_V18
)

add_custom_target(run_tests
    COMMAND $<TARGET_FILE:test_dungeon>
    DEPENDS test_dungeon
)
