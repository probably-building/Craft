cmake_minimum_required(VERSION 3.16)

project(craft)

FILE(GLOB SOURCE_FILES source/*.c)
FILE(GLOB SOURCE_WORLDGEN_FILES source/worldgen/*.c)

# Dependencies

set(DEPENDENCIES_DIR "${CMAKE_BINARY_DIR}/dependencies")

add_library(sqlite STATIC dependencies/sqlite/sqlite3.c)
add_library(glew STATIC dependencies/glew/src/glew.c)
target_compile_definitions(glew PUBLIC GLEW_STATIC)
add_library(lodepng STATIC dependencies/lodepng/lodepng.c)
add_library(noise STATIC dependencies/noise/noise.c)
add_library(tinycthread STATIC dependencies/tinycthread/tinycthread.c)

target_include_directories(sqlite PUBLIC dependencies/sqlite)
target_include_directories(glew PUBLIC dependencies/glew/include)
target_include_directories(lodepng PUBLIC dependencies/lodepng)
target_include_directories(noise PUBLIC dependencies/noise)
target_include_directories(tinycthread PUBLIC dependencies/tinycthread)

# GLFW

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)

set(GLFW_LIBRARY_TYPE STATIC)
add_subdirectory(dependencies/glfw)

# Dependency output directories

set_target_properties(sqlite PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${DEPENDENCIES_DIR}/sqlite"
)

set_target_properties(glew PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${DEPENDENCIES_DIR}/glew"
)

set_target_properties(lodepng PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${DEPENDENCIES_DIR}/lodepng"
)

set_target_properties(noise PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${DEPENDENCIES_DIR}/noise"
)

set_target_properties(tinycthread PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${DEPENDENCIES_DIR}/tinycthread"
)

set_target_properties(glfw PROPERTIES
    OUTPUT_NAME glfw
    ARCHIVE_OUTPUT_DIRECTORY "${DEPENDENCIES_DIR}/glfw"
)

# Craft

add_executable(craft
    ${SOURCE_FILES}
    ${SOURCE_WORLDGEN_FILES}
)

set_target_properties(craft PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
)

target_compile_options(craft PRIVATE
    -O3
    -Werror=implicit-function-declaration
    # -Wall
    # -Wextra
    # -Wpedantic
    # -Wconversion
    # -Wshadow
    # -Wformat=2
    # -Wstrict-prototypes
    # -Wmissing-prototypes
    # -Wold-style-definition
)

# External libraries

if(MINGW)
    set(CMAKE_LIBRARY_PATH ${CMAKE_LIBRARY_PATH}
        "C:/Program Files/CURL/lib"
        "C:/Program Files (x86)/CURL/lib")
    set(CMAKE_INCLUDE_PATH ${CMAKE_INCLUDE_PATH}
        "C:/Program Files/CURL/include"
        "C:/Program Files (x86)/CURL/include")
endif()

find_package(CURL REQUIRED)
find_package(OpenGL REQUIRED)

target_link_libraries(craft PRIVATE
    glfw
    sqlite
    glew
    lodepng
    noise
    tinycthread
    OpenGL::GL
    CURL::libcurl
)

if(UNIX)
    target_link_libraries(craft PRIVATE dl)
elseif(MINGW)
    target_link_libraries(craft PRIVATE ws2_32)
endif()
