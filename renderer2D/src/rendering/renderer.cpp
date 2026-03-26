#include "rendering/renderer.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <stdexcept>
#include <filesystem>
#include <sstream>
#include <fstream>

Renderer::Renderer() {

}

Renderer::~Renderer() {
	
}

void Renderer::onRender(Scene scene) {
	glClear(GL_COLOR_BUFFER_BIT);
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
	float vertices[] = {
		-0.5f, -0.5f,	//!< Bottom-left
		0.5f, -0.5f,	//!< Bottom-right
		-0.5f, 0.5f,	//!< Top-left
		0.5f, 0.5f	//!< Top_right
	};

	GLuint vbo; //!< Create VBO
	glCreateBuffers(1, &vbo);
	glNamedBufferStorage(vbo, sizeof(float) * 8, vertices, GL_DYNAMIC_STORAGE_BIT); //!< 8 is number of floats in vertex array

	GLuint vao; //!< Create VAO
	glCreateVertexArrays(1, &vao);
	/**
	 * First 0 references the binding point of VAO.
	 * Second 0 indicates the offset
	 * Final value of 2 is the stride
	 */
	glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(float) * 2); //!< 2 is referencing the stride
	glEnableVertexArrayAttrib(vao, 0);
	glVertexArrayAttribFormat(vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vao, 0, 0);

	GLuint vs, fs, shaderProgram;

	/** Bind Vertex Shader */
	const std::filesystem::path vsSrc = "./assets/shaders/quadVert.glsl";
	std::fstream vsHandle(vsSrc.c_str(), std::ios::in);

	std::stringstream sStream;
	sStream << vsHandle.rdbuf();
	vsHandle.close();

	vs = glCreateShader(GL_VERTEX_SHADER);
	if (vs == 0) {
		throw std::runtime_error("failed to create shader");
	}
	std::string tmp = sStream.str();
	const GLchar* source = tmp.c_str();

	glShaderSource(vs, 1, &source, 0);
	glCompileShader(vs);

	/** Bind Fragment Shader */
	const std::filesystem::path fsSrc = "./assets/shaders/quadFrag.glsl";
	std::fstream fsHandle(fsSrc.c_str(), std::ios::in);

	std::stringstream sStream_;
	sStream_ << fsHandle.rdbuf();
	fsHandle.close();

	fs = glCreateShader(GL_FRAGMENT_SHADER);
	if (fs == 0) {
		throw std::runtime_error("failed to create shader");
	}
	std::string tmp_ = sStream_.str();
	const GLchar* source_ = tmp_.c_str();

	glShaderSource(fs, 1, &source_, 0);
	glCompileShader(fs);

	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vs);
	glAttachShader(shaderProgram, fs);
	glLinkProgram(shaderProgram);

	glUseProgram(shaderProgram);
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	//glViewport(0, 0, 1024, 800);
}

void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col) {

}