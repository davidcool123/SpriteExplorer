cmake_minimum_required(VERSION 3.26)
project(SpriteExplorer)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG master
)
FetchContent_MakeAvailable(raylib)

add_executable(SpriteExplorer main.cpp)
target_link_libraries(SpriteExplorer raylib)

# Copy assets folder to build output on every build
add_custom_command(TARGET SpriteExplorer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:SpriteExplorer>/assets
)