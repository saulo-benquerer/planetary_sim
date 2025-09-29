cmake_minimum_required(VERSION 3.14)
project(blueprint)

set(CMAKE_CXX_STANDARD 17)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

include_directories("3party/glad/include")
include_directories("3party/glfw/include/GLFW")
include_directories("3party/stb-image")
include_directories("3party/imgui/include")
include_directories("core/include")
include_directories("opengl/include")
include_directories("tools/include")

add_subdirectory(3party/spdlog)
add_subdirectory(3party/glfw)

find_package(glm CONFIG REQUIRED)
find_package(spdlog)

file(GLOB blueprint_SRC
    core/src/*.cpp
    opengl/src/*.cpp
    tools/src/*.cpp
)

file(GLOB imgui_SRC
    3party/imgui/src/*.cpp
)

add_executable(blueprint 
	main.cpp 
	3party/glad/src/glad.c 
    3party/stb-image/stb_image.c
    ${imgui_SRC}
    ${blueprint_SRC}
)

target_link_libraries(${PROJECT_NAME} glfw glm::glm spdlog)

set_target_properties(blueprint PROPERTIES
  MACOSX_BUNDLE TRUE
  MACOSX_FRAMEWORK_IDENTIFIER org.cmake.ExecutableTarget
  RESOURCE "${RESOURCE_FILES}")

if (APPLE)
    message(STATUS "Platform is Apple")
    add_compile_definitions(PLATFORM_APPLE)
endif ()

if (WIN32)
    message(STATUS "Platform is Windows")
    add_compile_definitions(PLATFORM_WINDOWS)
endif ()