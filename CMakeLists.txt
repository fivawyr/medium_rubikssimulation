cmake_minimum_required(VERSION 3.16)
project(RubixTerm CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(raylib 5.0 QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib)
endif()
add_executable(rubix_term
    src/main.cpp
    src/CubeModel.cpp
    src/OrbitCamera.cpp
    src/AsciiCubeRenderer.cpp
    src/Theme.cpp
    src/ProgressTracker.cpp
    src/InputMapper.cpp
)
target_include_directories(rubix_term PRIVATE include)
target_link_libraries(rubix_term PRIVATE raylib)
if (APPLE)
    target_link_libraries(rubix_term PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()
add_custom_command(TARGET rubix_term POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:rubix_term>/data
)
add_executable(test_cube EXCLUDE_FROM_ALL src/test_cube.cpp src/CubeModel.cpp)
target_include_directories(test_cube PRIVATE include)

add_executable(test_progress EXCLUDE_FROM_ALL src/test_progress.cpp src/ProgressTracker.cpp)
target_include_directories(test_progress PRIVATE include)

add_executable(test_renderer_geom EXCLUDE_FROM_ALL src/test_renderer_geometry.cpp src/CubeModel.cpp)
target_include_directories(test_renderer_geom PRIVATE include)
