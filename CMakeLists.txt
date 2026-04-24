cmake_minimum_required(VERSION 3.16)
project(exercise CXX)

set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

set(WARN_LEVEL "none" CACHE STRING "Warning level: none | wall | strict | pedantic")
set_property(CACHE WARN_LEVEL PROPERTY STRINGS none wall strict pedantic)

add_executable(exercise main.cpp entity.cpp)

set(FLAGS_NONE     -Wno-conversion-null -Wno-format)
set(FLAGS_WALL     -Wall -Wextra)
set(FLAGS_STRICT   -Wall -Wextra -Wconversion -Wsign-compare -Wshadow)
set(FLAGS_PEDANTIC -Wall -Wextra -Wpedantic -Wconversion -Wsign-compare -Wshadow
                   -Wold-style-cast -Wnon-virtual-dtor -Wfloat-conversion
                   -Wunused-result -Wformat=2 -Werror)

if(WARN_LEVEL STREQUAL "none")
    target_compile_options(exercise PRIVATE ${FLAGS_NONE})
elseif(WARN_LEVEL STREQUAL "wall")
    target_compile_options(exercise PRIVATE ${FLAGS_WALL})
elseif(WARN_LEVEL STREQUAL "strict")
    target_compile_options(exercise PRIVATE ${FLAGS_STRICT})
elseif(WARN_LEVEL STREQUAL "pedantic")
    target_compile_options(exercise PRIVATE ${FLAGS_PEDANTIC})
endif()

message(STATUS "Warning level : ${WARN_LEVEL}")
