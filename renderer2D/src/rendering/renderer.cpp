#include "rendering/renderer.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <stdexcept>

Renderer::Renderer() {

}

Renderer::~Renderer() {
	
}

void Renderer::onRender(Scene scene) {

}

bool Renderer::CompileShader(GLuint shaderObj, std::string src, GLuint shaderType)
{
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

void Renderer::begin() {

}

void Renderer::end() {

}

void Renderer::flush() {

}

void Renderer::drawQuad() {

}