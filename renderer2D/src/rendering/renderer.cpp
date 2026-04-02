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

bool Renderer::CompileShader(GLuint shaderObj, std::string src, GLuint shaderType) {
	return true;
}

void Renderer::begin() {

}

void Renderer::end() {

}

void Renderer::flush() {

}

void Renderer::drawQuad() {
	glm::vec2 vertices[] = {
		glm::vec2( - 0.5f, -0.5f),	//!< Bottom-left
		glm::vec2(0.5f, -0.5f),		//!< Bottom-right
		glm::vec2(-0.5f, 0.5f),		//!< Top-left
		glm::vec2(0.5f, 0.5f)		//!< Top_right
	};

	GLuint vbo; //!< Create VBO
	glCreateBuffers(1, &vbo);
	glNamedBufferStorage(vbo, sizeof(glm::vec2) * 4, vertices, GL_DYNAMIC_STORAGE_BIT); //!< 4 is number of vec2 in vertex array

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

	/** Bind Vertex Shader */
	const std::filesystem::path vsSrc = "./assets/shaders/quadVert.glsl";
	std::fstream vsHandle(vsSrc.c_str(), std::ios::in);

	std::stringstream sStream;
	sStream << vsHandle.rdbuf();
	vsHandle.close();

	GLuint vs, fs, shaderProgram;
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

	/** Create shader program and attach VS and FS */
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vs);
	glAttachShader(shaderProgram, fs);
	glLinkProgram(shaderProgram);

	glUseProgram(shaderProgram);
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void Renderer::drawQuadSSBO() {
	glm::vec2 vertices[] = {
		glm::vec2(-0.5f, -0.5f),	//!< Bottom-left
		glm::vec2(0.5f, -0.5f),		//!< Bottom-right
		glm::vec2(-0.5f, 0.5f),		//!< Top-left
		glm::vec2(0.5f, 0.5f)		//!< Top_right
	};

	uint32_t indices[] = {
		0, 1, 2, 0, 2, 3 //!< Indexs for two triangles that make up the quad (0,1,2) and (0,2,3)
	};

	/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
	for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
		m_cpuVertBuffer.push_back({
			.colour = m_defaultColour,
			.position = vertices[i],
			.uv = glm::vec2(0.f, 0.f),
			.textureHandle = m_defaultTextureHandle
		});
	}

	/** Push indices to CPU-side vertex buffer to be accessed by SSBO */
	for (int i = 0; i < 6; i++) { //!< Only working with quads so 6 indices
		m_cpuIndexBuffer.push_back(indices[i]);
	}

	const size_t sizeVertices = sizeof(Vertex) * m_cpuVertBuffer.size();
	const size_t sizeIndices = sizeof(uint32_t) * m_cpuIndexBuffer.size();

	GLuint dataIndices, dataVertices;

	/** Create IBO */
	glCreateBuffers(1, &dataIndices);
	glNamedBufferStorage(dataIndices, sizeIndices, (const void*) m_cpuIndexBuffer.data(), 0);

	/** Create VBO */
	glCreateBuffers(1, &dataVertices);
	glNamedBufferStorage(dataVertices, sizeVertices, (const void*) m_cpuVertBuffer.data(), 0);

	GLuint vao; //!< Create VAO
	glCreateBuffers(1, &vao);
	glBindVertexArray(vao);
	glVertexArrayElementBuffer(vao, dataIndices);

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dataIndices);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, dataVertices);

	/** Bind Vertex Shader */
	const std::filesystem::path vsSrc = "./assets/shaders/quadPVPVert.glsl";
	std::fstream vsHandle(vsSrc.c_str(), std::ios::in);

	std::stringstream sStream;
	sStream << vsHandle.rdbuf();
	vsHandle.close();

	GLuint vs, fs, shaderProgram;
	vs = glCreateShader(GL_VERTEX_SHADER);
	if (vs == 0) {
		throw std::runtime_error("failed to create shader");
	}
	std::string tmp = sStream.str();
	const GLchar* source = tmp.c_str();

	glShaderSource(vs, 1, &source, 0);
	glCompileShader(vs);

	/** Bind Fragment Shader */
	const std::filesystem::path fsSrc = "./assets/shaders/quadPVPFrag.glsl";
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

	/** Create shader program and attach VS and FS */
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vs);
	glAttachShader(shaderProgram, fs);
	glLinkProgram(shaderProgram);

	glUseProgram(shaderProgram);
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

/** Overloaded drawQuad function that takes in vertex attributes directly */ 
void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col) {

}

/** Overloaded drawQuad function that takes in vertex attributes directly, with an additional texture handle parameter */ 
void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col, uint64_t texHandle) {

}