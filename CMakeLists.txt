cmake_minimum_required(VERSION 3.20)
project(Chess C)

set(CMAKE_C_STANDARD 99)

# 1. Define where raylib is located on your PC
set(RAYLIB_SRC "C:/raylib/raylib/src")

# 2. Add the include directory (so #include "raylib.h" works)
include_directories(${RAYLIB_SRC})
include_directories(include)

# 3. Add the executable
add_executable(${PROJECT_NAME} main.c
        src/Grid.c
        src/MouseInput.c
        src/Selection.c)

# 4. Link the raylib library and Windows dependencies
# Note: We point directly to the compiled library file in your src folder
target_link_libraries(${PROJECT_NAME}
        "${RAYLIB_SRC}/libraylib.a"
        opengl32
        gdi32
        winmm
)