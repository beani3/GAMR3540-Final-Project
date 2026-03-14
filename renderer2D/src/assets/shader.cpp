/**
 * @file shader.cpp
 * @brief Implements the Shader class used for compiling OpenGL shaders.
 */
#include "assets/shader.hpp"
#include <iostream>

 /**
  * @brief Constructs a Shader and compiles its vertex and fragment shaders.
  *
  * This constructor compiles the shader sources provided in the
  * ShaderDescription structure.
  *
  * @param shaderObj   OpenGL shader object handle (output parameter).
  * @param desc        ShaderDescription containing vertex and fragment source code.
  * @param shaderType  OpenGL shader type (e.g. GL_VERTEX_SHADER or GL_FRAGMENT_SHADER).
  *
  * @throws std::runtime_error If shader creation or compilation fails.
  */
Shader::Shader(GLuint shaderObj, const ShaderDescription& desc, GLuint shaderType) {
	CompileShader(shaderObj, desc.vertexSrc, shaderType); //!< Compile Vertex Shader
	CompileShader(shaderObj, desc.fragmentSrc, shaderType); //!< Compile Fragment Shader
}

/**
 * @brief Creates and compiles an OpenGL shader from source code.
 *
 * This function creates a shader object, assigns source code to it,
 * and compiles it. Compilation status is checked and an exception
 * is thrown on failure.
 *
 * @param shaderObj   Reference to an OpenGL shader object handle.
 * @param src         GLSL source code as a string.
 * @param shaderType  Type of shader to create (e.g. GL_VERTEX_SHADER).
 *
 * @return true if the shader compiles successfully.
 *
 * @throws std::runtime_error If shader creation or compilation fails.
 */
bool Shader::CompileShader(GLuint shaderObj, const std::string& src, GLuint shaderType) {
	shaderObj = glCreateShader(shaderType); //!< Create shader object
	if (shaderObj == 0) {
		throw std::runtime_error("failed to create shader");
	}

	const char* source = src.c_str(); //!< Set the source code of shader
	glShaderSource(shaderObj, 1, &source, 0);
	glCompileShader(shaderObj);

	GLint compiled = 0;
	glGetShaderiv(shaderObj, GL_COMPILE_STATUS, &compiled); //!< Checks compile status and return GL_TRUE or GL_FALSE
	if (compiled == GL_FALSE) {
		glDeleteShader(shaderObj);
		throw std::runtime_error("failed to compile shader");
	}
}
