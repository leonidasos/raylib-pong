cmake_minimum_required(VERSION 3.31)

project(pong CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Raylib
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
#set(CMAKE_EXPORT_COMPILE_COMMANDS  ON)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
        GIT_TAG "master"
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)

file(GLOB_RECURSE PROJECT_SOURCES "src/**")

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# ---------------------------------------------------------------------
# target linking , compiling
target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Linkowanie biblioteki Raylib
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# assets
target_compile_definitions(${PROJECT_NAME} PUBLIC
        ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/assets/"
)

# Directory for binary files
set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
)