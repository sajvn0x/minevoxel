cmake_minimum_required(VERSION 3.25)
project(minevortex LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(minevortex LANGUAGES C CXX)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(assimp REQUIRED)
find_package(Freetype REQUIRED)

add_executable(
	minevortex

	# opengl
	src/glad.c

	# imgui
	vendor/imgui/imgui_draw.cpp
	vendor/imgui/imgui_impl_glfw.cpp
	vendor/imgui/imgui_impl_opengl3.cpp
	vendor/imgui/imgui_tables.cpp
	vendor/imgui/imgui_widgets.cpp
	vendor/imgui/imgui.cpp

	# source
	src/main.cpp
	src/app.cpp
	src/shader.cpp
	src/camera.cpp
	src/mesh.cpp
	src/model.cpp
	src/text.cpp
	src/cube.cpp
)

target_include_directories(minevortex PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor
	PRIVATE ${FREETYPE_INCLUDE_DIRS}
)

target_link_libraries(
	minevortex
	PRIVATE OpenGL::OpenGL
	glfw
	assimp
	freetype
)

