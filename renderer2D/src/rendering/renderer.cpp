#include "rendering/renderer.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include "windows/window.hpp"
#include <stdexcept>
#include <sstream>
#include <fstream>
#include <glm/ext/matrix_clip_space.hpp>

Renderer::Renderer() {

}

Renderer::~Renderer() {
	
}

void Renderer::onRender(Scene scene) {
	glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::begin() {

}

void Renderer::end() {

}

void Renderer::flush() {

}

bool Renderer::CompileShader(GLuint shaderObj, const std::filesystem::path& src, GLuint shaderType)
{
	std::fstream vsHandle(src.c_str(), std::ios::in);

	std::stringstream sStream;
	sStream << vsHandle.rdbuf();
	vsHandle.close();

	shaderObj = glCreateShader(shaderType);
	if (shaderObj == 0) {
		throw std::runtime_error("failed to create shader");
	}
	std::string tmp = sStream.str();
	const GLchar* source = tmp.c_str();

	glShaderSource(shaderObj, 1, &source, 0);
	glCompileShader(shaderObj);

	return true; //!< Doesn't crash but is just black screen
}

void Renderer::drawQuad() {
	glm::vec2 vertices[] = {
		glm::vec2(-0.5f, -0.5f),	//!< Bottom-left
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
	glBindVertexArray(vao);

	/** Bind Vertex Shader */
	GLuint vs = 0;
	const std::filesystem::path vsSrc = "./assets/shaders/quadPVPVert.glsl";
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
	GLuint fs = 0;
	const std::filesystem::path fsSrc = "./assets/shaders/quadPVPFrag.glsl";
	
	std::fstream vsHandle(fsSrc.c_str(), std::ios::in);

	std::stringstream sStream;
	sStream << vsHandle.rdbuf();
	vsHandle.close();

	fs = glCreateShader(GL_FRAGMENT_SHADER);
	if (fs == 0) {
		throw std::runtime_error("failed to create shader");
	}
	std::string tmp = sStream.str();
	const GLchar* source = tmp.c_str();

	glShaderSource(fs, 1, &source, 0);
	glCompileShader(fs);

	/** Create shader program and attach VS and FS */
	GLuint shaderProgram = 0;
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vs);
	glAttachShader(shaderProgram, fs);
	glLinkProgram(shaderProgram);

	glUseProgram(shaderProgram);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); //!< Draw the quad using the vertex data from the VBO
}

void Renderer::drawQuadSSBO() {
	m_cpuVertBuffer.clear(); //!< Clear CPU vertex buffer to prepare for new data from SSBO

	glm::vec2 vertices[] = {
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)		//!< Top_right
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

	GLuint dataVertices;

	/** Create VBO */
	glCreateBuffers(1, &dataVertices);
	glNamedBufferStorage(dataVertices, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*) m_cpuVertBuffer.data(), 0);

	GLuint vao; //!< Create VAO
	glCreateVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dataVertices);

	/** Bind Vertex Shader */
	GLuint vs = 0;
	const std::filesystem::path vsSrc = "./assets/shaders/quadPVPVert.glsl";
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
	GLuint fs = 0;
	const std::filesystem::path fsSrc = "./assets/shaders/quadPVPFrag.glsl";

	std::fstream vsHandle(fsSrc.c_str(), std::ios::in);

	std::stringstream sStream;
	sStream << vsHandle.rdbuf();
	vsHandle.close();

	fs = glCreateShader(GL_FRAGMENT_SHADER);
	if (fs == 0) {
		throw std::runtime_error("failed to create shader");
	}
	std::string tmp = sStream.str();
	const GLchar* source = tmp.c_str();

	glShaderSource(fs, 1, &source, 0);
	glCompileShader(fs);

	/** Create shader program and attach VS and FS */
	GLuint shaderProgram = 0;
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vs);
	glAttachShader(shaderProgram, fs);
	glLinkProgram(shaderProgram);

	glUseProgram(shaderProgram);

	/** Binding camera uniform */
	glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
	GLuint viewLoc = glGetUniformLocation(shaderProgram, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader

	glm::mat4 projection = glm::ortho(0, 1024, 0, 800, 1, 100); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
	GLuint projLoc = glGetUniformLocation(shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); //!< Draw the quad using the vertex data from the SSBO
}

/** Overloaded drawQuad function that takes in vertex attributes directly */ 
void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col) {

}

/** Overloaded drawQuad function that takes in vertex attributes directly, with an additional texture handle parameter */ 
void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col, uint64_t texHandle) {

}