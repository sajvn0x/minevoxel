cmake_minimum_required(VERSION 3.25)
project(minevortex LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(minevortex LANGUAGES C CXX)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(
	minevortex
	src/glad.c
	src/main.cpp
	src/app.cpp
	src/shader.cpp
	src/camera.cpp
)

target_include_directories(minevortex PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor
)

target_link_libraries(
	minevortex
	PRIVATE OpenGL::OpenGL
	glfw
)

