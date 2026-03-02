# CMakeList.txt follows same structure as one provided in GAMR3531

set(APPLICATION_NAME "demo")

project(${APPLICATION_NAME} VERSION 1.0.0)

# Application Files

# Shader Files
#set (PROJECT_SHADER_FILES
#)

# Header Files
set (PROJECT_HEADER_FILES
	"include/demo.hpp"
	"include/core/application.hpp"
)

# Source Files
set (PROJECT_SOURCE_FILES
	"src/main.cpp"
	"src/demo.cpp"
	"src/core/application.cpp"
)

# Add excutable target and include directory
add_executable(${APPLICATION_NAME} ${PROJECT_SOURCE_FILES} ${PROJECT_HEADER_FILES})
target_include_directories(${APPLICATION_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(${APPLICATION_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/demo/include")

# Visual Studio filters
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "src" FILES ${PROJECT_SOURCE_FILES})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/include" PREFIX "include" FILES ${PROJECT_HEADER_FILES})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders" PREFIX "shaders" FILES ${PROJECT_SHADER_FILES})

# Add the shader files to the target so they appear in Visual Studio
target_sources(${APPLICATION_NAME} PRIVATE ${PROJECT_SHADER_FILES})

# Use C++20
set_target_properties(${APPLICATION_NAME} PROPERTIES CXX_STANDARD 20)

target_link_libraries(${APPLICATION_NAME} PRIVATE "renderer2D")

set_target_properties(${APPLICATION_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})