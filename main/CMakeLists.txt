cmake_minimum_required(VERSION 3.16)

project(gravity LANGUAGES C)

find_package(SDL3 REQUIRED CONFIG)

add_executable(gravity main.c)

set_target_properties(gravity PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

target_link_libraries(gravity PRIVATE SDL3::SDL3 m)