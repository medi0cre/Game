cmake_minimum_required(VERSION 3.26)

project(Game LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(Game
    src/main.c
    src/Game.c
    src/Arena.c
    src/Assets.c
    src/System.c
    src/Entity.c
    src/Enemy.c
    src/Utils.c
    src/LevelEditor.c
)

target_include_directories(Game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# raylib
target_include_directories(Game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib/include)
target_link_directories(Game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib/lib)
target_link_libraries(Game PRIVATE
	raylib
	winmm
)

# raygui
target_include_directories(Game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/raygui/include)

target_compile_options(Game PRIVATE
	-Wall
	-Wextra
	-Wpedantic
)
