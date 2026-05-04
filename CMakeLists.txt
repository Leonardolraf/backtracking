cmake_minimum_required(VERSION 3.16)
project(maze_backtracking
        VERSION 1.0.0
        DESCRIPTION "Rato no Labirinto via Backtracking (Disciplina de IA)"
        LANGUAGES CXX)

# C++17 estrito, conforme exigido na proposta do projeto.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Avisos rigorosos para garantir qualidade do codigo.
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(maze_backtracking
    src/main.cpp
    src/Maze.cpp
    src/Solution.cpp
    src/BacktrackingMazeSolver.cpp
)

target_include_directories(maze_backtracking PRIVATE include)
