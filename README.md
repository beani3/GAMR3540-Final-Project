# 2D Renderer Final Year Project - DRAFT
## James Tebbutt (P2802744)
### Project Intentions
My Intentions for the project is to create a functional 2D renderer with Programmable vertex pulling and make a demo in the engine to show it off. The scope of the game depends on the time it takes to write the renderer and all of its components.<br>
### CMake Structure
The root CMakeLists.txt looks this:
```cmake
# CMakeList.txt follows same structure as one provided in GAMR3531

cmake_minimum_required(VERSION 3.10...3.29)

project("FYP" VERSION 1.0.0)

# Prevent windows.h min max macros upsetting std::min and std:max from algorithm.h
add_compile_definitions(NOMINMAX)

# Give access to the root CMakeLists.txt (this) file  and README in Solution explorer
add_custom_target(CMakeRoot SOURCES ${CMAKE_SOURCE_DIR}/CMakeLists.txt ${CMAKE_SOURCE_DIR}/README.md)

# Add renderer2D
add_subdirectory("renderer2D")

# Add demo
add_subdirectory("demo")

# Add finalProject
add_subdirectory("finalProject")

# Startup project
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT finalProject)
```
This creates the .sln and adds the subdirectories to the Visual Studio. The CMake files for the aformentioned subdirectories are structured as followed.
```Cmake
# CMakeList.txt follows same structure as one provided in GAMR3531

cmake_minimum_required(VERSION 3.10...3.29)

project("FYP" VERSION 1.0.0)

# Prevent windows.h min max macros upsetting std::min and std:max from algorithm.h
add_compile_definitions(NOMINMAX)

# Give access to the root CMakeLists.txt (this) file  and README in Solution explorer
add_custom_target(CMakeRoot SOURCES ${CMAKE_SOURCE_DIR}/CMakeLists.txt ${CMAKE_SOURCE_DIR}/README.md)

# Add renderer2D
add_subdirectory("renderer2D")

# Add demo
add_subdirectory("demo")

# Add finalProject
add_subdirectory("finalProject")

# Startup project
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT finalProject)
```
Demo and finalProject are structured identically. However, the CMake for the renderer2D has more for installing dependencies to the project. Examples being ENTT, and tracy. 
```cmake
FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 		1.0.1
)

FetchContent_Declare(
	glfw 
	GIT_REPOSITORY	https://github.com/glfw/glfw.git 
	GIT_TAG			3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  glad
  GIT_REPOSITORY https://github.com/SimonCouplandDMU/DMUGlad.git
  GIT_TAG        gl4.6_core_ARB_bindless_texure
 )

FetchContent_Declare(tracy
	GIT_REPOSITORY https://github.com/wolfpld/tracy.git 
	GIT_TAG v0.13.1
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

FetchContent_Declare(entt
	GIT_REPOSITORY https://github.com/skypjack/entt.git
	GIT_TAG	v3.13.2
)
```
ENTT is a 3rd party library for an entity component system. This was covered in the previous module and it made sense that if I wanted to use it, to implement it from the beginning rather than make the change part-way through. Tracy is a profiling application that I plan to utilise to continually optimise during devlopment.<br>
### Getting Started