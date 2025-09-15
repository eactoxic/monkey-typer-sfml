cmake_minimum_required(VERSION 3.30)
project(MonkeyTyperProject)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt
        GIT_TAG 11.0.2
        GIT_SHALLOW ON
        SYSTEM
)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.x
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)

FetchContent_MakeAvailable(SFML fmt)

add_executable(MonkeyTyperProject main.cpp)

target_link_libraries(MonkeyTyperProject PRIVATE SFML::Graphics fmt::fmt)

add_custom_command(TARGET MonkeyTyperProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:MonkeyTyperProject>/assets
)
