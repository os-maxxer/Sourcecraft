cmake_minimum_required(VERSION 3.10)
project(Sourcecraft LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

option(BUILD_LINUX "Build for Linux using pkg-config and system SDL2/SDL2_ttf" ON)
option(BUILD_WINDOWS "Build for Windows using installed SDL2/SDL2_ttf" OFF)

if(BUILD_LINUX AND BUILD_WINDOWS)
    message(FATAL_ERROR "Only one of BUILD_LINUX or BUILD_WINDOWS may be enabled.")
endif()

if(APPLE)
    message(FATAL_ERROR "macOS is not supported by this project.")
endif()

if(BUILD_LINUX)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED sdl2)
    pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)
    include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS})
    link_directories(${SDL2_LIBRARY_DIRS} ${SDL2_TTF_LIBRARY_DIRS})
    set(SOURCECRAFT_LIBS ${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARIES} GL)
elseif(BUILD_WINDOWS)
    find_path(SDL2_INCLUDE_DIR SDL.h HINTS $ENV{SDL2_DIR}/include PATH_SUFFIXES SDL2)
    find_library(SDL2_LIBRARY NAMES SDL2 SDL2.dll PATHS $ENV{SDL2_DIR}/lib)
    find_path(SDL2_TTF_INCLUDE_DIR SDL_ttf.h HINTS $ENV{SDL2_TTF_DIR}/include PATH_SUFFIXES SDL2)
    find_library(SDL2_TTF_LIBRARY NAMES SDL2_ttf SDL2_ttf.dll PATHS $ENV{SDL2_TTF_DIR}/lib)
    find_package(OpenGL REQUIRED)
    if(NOT SDL2_INCLUDE_DIR OR NOT SDL2_LIBRARY OR NOT SDL2_TTF_INCLUDE_DIR OR NOT SDL2_TTF_LIBRARY)
        message(FATAL_ERROR "SDL2 and SDL2_ttf development files were not found for Windows. Set SDL2_DIR and SDL2_TTF_DIR or install SDL2 dev packages.")
    endif()
    include_directories(${SDL2_INCLUDE_DIR} ${SDL2_TTF_INCLUDE_DIR})
    if(TARGET OpenGL::GL)
        set(SOURCECRAFT_LIBS ${SDL2_LIBRARY} ${SDL2_TTF_LIBRARY} OpenGL::GL)
    else()
        set(SOURCECRAFT_LIBS ${SDL2_LIBRARY} ${SDL2_TTF_LIBRARY} ${OPENGL_gl_LIBRARY})
    endif()
else()
    message(FATAL_ERROR "No build platform selected. Enable either BUILD_LINUX or BUILD_WINDOWS.")
endif()

add_executable(sourcecraft
    src/main.cpp
    src/app.cpp
    src/renderer.cpp
    src/ui.cpp
    src/world.cpp
    src/world_io.cpp
    src/mesher.cpp
)

target_include_directories(sourcecraft PRIVATE src)
if(BUILD_LINUX)
    target_compile_options(sourcecraft PRIVATE ${SDL2_CFLAGS_OTHER})
endif()
target_link_libraries(sourcecraft PRIVATE ${SOURCECRAFT_LIBS})
