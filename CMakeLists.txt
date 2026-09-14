cmake_minimum_required(VERSION 3.20)

project(SnakeSFML
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Fetch SFML 2.6.1 automatically.
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SFML)

# Build the game.
add_executable(snake
    src/main.cpp
    src/Button.cpp
    src/Food.cpp
    src/GameController.cpp
    src/Snake.cpp
    src/SnakeSegment.cpp
)

# Find headers in the include/ directory.
target_include_directories(snake PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link SFML.
target_link_libraries(snake PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

# Copy everything in assets/ next to the executable.
add_custom_command(TARGET snake POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:snake>/assets
)

# Copy SFML DLLs next to the executable on Windows.
if(WIN32)
    add_custom_command(TARGET snake POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE_DIR:snake>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE_DIR:snake>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE_DIR:snake>
    )
endif()