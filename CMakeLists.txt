
cmake_minimum_required(VERSION 3.20)

project(nescape
    VERSION 0.5
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(NESCAPE_DEVKIT "Enable NEScape DevKit" OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

set(CMAKE_C_FLAGS_RELEASE   "-O2")
set(CMAKE_CXX_FLAGS_RELEASE "-O2")

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/devkit/*.cpp"
)

add_executable(nescape
    ${SOURCES}
    extern/ini/ini.c
    extern/blip_buf/blip_buf.c
)

target_include_directories(nescape PRIVATE
    include
    src
    extern
    devkit
    ${SDL2_STATIC_INCLUDE_DIRS}
    ${SDL2_IMAGE_STATIC_INCLUDE_DIRS}
)

target_compile_options(nescape PRIVATE
    ${SDL2_STATIC_CFLAGS_OTHER}
    ${SDL2_IMAGE_STATIC_CFLAGS_OTHER}
)

target_link_directories(nescape PRIVATE
    ${SDL2_STATIC_LIBRARY_DIRS}
    ${SDL2_IMAGE_STATIC_LIBRARY_DIRS}
)

target_link_libraries(nescape PRIVATE
    ${SDL2_STATIC_LIBRARIES}
    ${SDL2_IMAGE_STATIC_LIBRARIES}
)

if(WIN32)
    target_link_libraries(nescape PRIVATE
        winmm
        "${CMAKE_CURRENT_SOURCE_DIR}/img/logo.res"
    )
endif()

if(NESCAPE_DEVKIT)
    target_compile_definitions(nescape PRIVATE NESCAPE_DEVKIT)
endif()

target_link_options(nescape PRIVATE -static -s)



