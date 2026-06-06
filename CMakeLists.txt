cmake_minimum_required(VERSION 3.10)

# 1. Project name and C++ standard configuration
project(TicTacToe-LV2)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. Recursively find all source files in src/ and its subdirectories
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 3. Find SDL packages
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_mixer REQUIRED)

# 4. Define the executable target
add_executable(game ${SOURCES})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/test")

# 5. Add include directories
target_include_directories(game PRIVATE 
    ${SDL2_INCLUDE_DIRS} # Include path for SDL2
)

# 6. Link libraries
target_link_libraries(game PRIVATE 
    mingw32
    SDL2::SDL2main
    SDL2::SDL2         # Link SDL2 (standard way)
    SDL2_ttf::SDL2_ttf
    SDL2_image::SDL2_image
    SDL2_mixer::SDL2_mixer
)

# 7. Set the output directory for the executable
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# 8. Compiler options for warnings and optimization
if(MSVC)
    target_compile_options(game PRIVATE /W4 /O2)
else()
    target_compile_options(game PRIVATE -Wall -Wextra -O0)
endif()

# Copy assets/ to build/
add_custom_command(TARGET game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:game>/assets
)