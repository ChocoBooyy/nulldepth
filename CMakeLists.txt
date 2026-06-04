cmake_minimum_required(VERSION 3.21)
project(Nulldepth CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Nulldepth
        src/main.cpp
        src/core/app.cpp
        src/core/game.cpp
        src/entities/player.cpp
        src/entities/enemy.cpp
        src/entities/bullet.cpp
        src/entities/explosion.cpp
        src/render/renderer.cpp
        src/io/score.cpp
)

target_include_directories(Nulldepth PRIVATE
        src
        src/core
        src/entities
        src/render
        src/io
        src/util
)

find_package(SDL2 CONFIG REQUIRED)
target_link_libraries(Nulldepth PRIVATE
        $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
        SDL2::SDL2
)

find_package(sdl2-gfx CONFIG REQUIRED)
target_link_libraries(Nulldepth PRIVATE SDL2::SDL2_gfx)

add_custom_command(TARGET Nulldepth POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:Nulldepth>
        $<TARGET_FILE_DIR:Nulldepth>
        COMMAND_EXPAND_LISTS
)
