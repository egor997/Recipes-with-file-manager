cmake_minimum_required(VERSION 3.10)

project(project3_lab3 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wpedantic -Werror")

include_directories(${CMAKE_SOURCE_DIR}/include)

add_library(recipe_lib STATIC
    src/Recipe.cpp
    src/File_manager.cpp
    src/Ingredient.cpp
)

add_executable(main
    src/main.cpp
)

target_link_libraries(main
    recipe_lib
)

enable_testing()
add_subdirectory(tests)