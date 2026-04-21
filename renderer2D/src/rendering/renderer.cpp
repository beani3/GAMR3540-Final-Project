#include "rendering/renderer.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include "windows/window.hpp"
#include <stdexcept>
#include <sstream>
#include <fstream>
#include <glm/ext/matrix_clip_space.hpp>
#include "stbImage/stb_image.h"

Renderer::Renderer() {
	glViewport(0, 0, 1024, 800); //!< Set viewport to match window dimensions
	
	/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
	for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
		m_cpuVertBuffer.push_back({
			.colour = m_defaultColour,
			.position = m_quadVertices[i],
			.uv = glm::vec2(0.f, 0.f),
			});
	}

	GLuint quadVao; //!< Create VAO
	glCreateVertexArrays(1, &quadVao);
	glBindVertexArray(quadVao);

	GLuint dataVertices; //!< Create VBO for vertices
	glCreateBuffers(1, &dataVertices);
	glNamedBufferStorage(dataVertices, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data(), GL_DYNAMIC_STORAGE_BIT);

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dataVertices); //!< Bind VBO to SSBO binding point 0 for shader access

	GLuint vs = 0;
	std::filesystem::path vsSrc = "./assets/shaders/quadPVPVert.glsl";
	CompileShader(vs, vsSrc, GL_VERTEX_SHADER);
	GLuint fs = 0;
	std::filesystem::path fsSrc = "./assets/shaders/quadPVPFrag.glsl";
	CompileShader(fs, fsSrc, GL_FRAGMENT_SHADER);

	GLuint shaderProgram = 0;
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vs);
	glAttachShader(shaderProgram, fs);
	glLinkProgram(shaderProgram);

	/** Binding camera uniform */
	glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
	GLuint viewLoc = glGetUniformLocation(shaderProgram, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader

	glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
	GLuint projLoc = glGetUniformLocation(shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader
}

Renderer::~Renderer() {
	
}

void Renderer::onRender(Scene& scene) {

}

void Renderer::end() {

}

void Renderer::flush() {

}

GLuint Renderer::CompileShader(GLuint shaderObj, const std::filesystem::path& src, GLuint shaderType)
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

	return shaderObj;
}

void Renderer::drawQuad() {
	//glm::vec2 vertices[] = {
	//	glm::vec2(-0.5f, -0.5f),	//!< Bottom-left
	//	glm::vec2(0.5f, -0.5f),		//!< Bottom-right
	//	glm::vec2(-0.5f, 0.5f),		//!< Top-left
	//	glm::vec2(0.5f, 0.5f)		//!< Top_right
	//};

	//GLuint vbo; //!< Create VBO
	//glCreateBuffers(1, &vbo);
	//glNamedBufferStorage(vbo, sizeof(glm::vec2) * 4, vertices, GL_DYNAMIC_STORAGE_BIT); //!< 4 is number of vec2 in vertex array

	//GLuint vao; //!< Create VAO
	//glCreateVertexArrays(1, &vao);
	///**
	// * First 0 references the binding point of VAO.
	// * Second 0 indicates the offset
	// * Final value of 2 is the stride
	// */
	//glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(float) * 2); //!< 2 is referencing the stride
	//glEnableVertexArrayAttrib(vao, 0);
	//glVertexArrayAttribFormat(vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
	//glVertexArrayAttribBinding(vao, 0, 0);
	//glBindVertexArray(vao);

	///** Bind Vertex Shader */
	//GLuint vs, fs, shaderProgram;
	//const std::filesystem::path vsSrc = "./assets/shaders/quadVert.glsl";
	//std::fstream vsHandle(vsSrc.c_str(), std::ios::in);

	//std::stringstream sStream;
	//sStream << vsHandle.rdbuf();
	//vsHandle.close();

	//vs = glCreateShader(GL_VERTEX_SHADER);
	//if (vs == 0) {
	//	throw std::runtime_error("failed to create shader");
	//}
	//std::string tmp = sStream.str();
	//const GLchar* source = tmp.c_str();

	//glShaderSource(vs, 1, &source, 0);
	//glCompileShader(vs);

	///** Bind Fragment Shader */
	//const std::filesystem::path fsSrc = "./assets/shaders/quadFrag.glsl";
	//std::fstream fsHandle(fsSrc.c_str(), std::ios::in);

	//std::stringstream sStream_;
	//sStream_ << fsHandle.rdbuf();
	//fsHandle.close();

	//fs = glCreateShader(GL_FRAGMENT_SHADER);
	//if (fs == 0) {
	//	throw std::runtime_error("failed to create shader");
	//}
	//std::string tmp_ = sStream_.str();
	//const GLchar* source_ = tmp_.c_str();

	//glShaderSource(fs, 1, &source_, 0);
	//glCompileShader(fs);

	///** Create shader program and attach VS and FS */
	//shaderProgram = glCreateProgram();
	//glAttachShader(shaderProgram, vs);
	//glAttachShader(shaderProgram, fs);
	//glLinkProgram(shaderProgram);

	//glUseProgram(shaderProgram);

	//glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); //!< Draw the quad using the vertex data from the VBO
}

void Renderer::drawQuadSSBO() {

	/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
	//for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
	//	m_cpuVertBuffer.push_back({
	//		.colour = m_defaultColour,
	//		.position = m_quadVertices[i],
	//		.uv = glm::vec2(0.f, 1.f),
	//		});
	//}

	//GLuint quadVao; //!< Create VAO
	//glCreateVertexArrays(1, &quadVao);
	//glBindVertexArray(quadVao);

	///** Create VBO */
	//GLuint dataVertices;
	//glCreateBuffers(1, &dataVertices);
	//glNamedBufferStorage(dataVertices, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data(), 0);

	//glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dataVertices);

	/** Bind Vertex Shader */
	GLuint vs = 0;
	const std::filesystem::path vsSrc = "./assets/shaders/quadPVPVert.glsl";
	/*std::fstream vsHandle(vsSrc.c_str(), std::ios::in);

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
	glCompileShader(vs);*/
	vs = CompileShader(vs, vsSrc, GL_VERTEX_SHADER);

	/** Bind Fragment Shader */
	GLuint fs = 0;
	const std::filesystem::path fsSrc = "./assets/shaders/quadPVPFrag.glsl";
	/*std::fstream fsHandle(fsSrc.c_str(), std::ios::in);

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
	glCompileShader(fs);*/
	fs = CompileShader(fs, fsSrc, GL_FRAGMENT_SHADER);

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

	glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
	GLuint projLoc = glGetUniformLocation(shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); //!< Draw the quad using the vertex data from the SSBO
}

void Renderer::drawTexturedQuad() {
	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	/** Setting texture parameters */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width = 512;
	int height = 512;
	int channels = 4;

	/** Load data of texture */
	unsigned char* data = stbi_load("./assets/textures/missing_texture.png", &width, &height, &channels, 4);
	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	} else {
		throw std::runtime_error("Failed to load texture");
	}
	stbi_image_free(data);

	glm::vec2 vertices[] = {
		// Positions							
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)		//!< Top-right
	};

	glm::vec2 uvs[] = {
		glm::vec2(1.f, 1.f),	//!< Bottom-left
		glm::vec2(1.f, 0.f),	//!< Bottom-right
		glm::vec2(0.f, 0.f),	//!< Top-left
		glm::vec2(0.f, 1.f)		//!< Top-right
	};

	// Move textures to SSBO.
	GLuint handle = 0;
	handle = glGetTextureHandleARB(texture); //!< Get texture handle for bindless textures (not used in shader yet)
	glMakeImageHandleResidentARB(handle, GL_READ_WRITE); //!< Make texture handle resident for shader access (not used in shader yet)

	/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
	for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
		m_cpuVertBuffer.push_back({
			.colour = m_defaultColour,
			.position = vertices[i],
			.uv = uvs[i],
		});
	}

	/** Create VBO */
	GLuint dataVertices;
	glCreateBuffers(1, &dataVertices);
	glNamedBufferStorage(dataVertices, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data(), 0);

	GLuint quadVao; //!< Create VAO
	glCreateVertexArrays(1, &quadVao);
	glBindVertexArray(quadVao);

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dataVertices);

	/** Bind Vertex Shader */
	GLuint vs, fs, shaderProgram;
	const std::filesystem::path vsSrc = "./assets/shaders/texturedQuadVert.glsl";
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
	const std::filesystem::path fsSrc = "./assets/shaders/texturedQuadFrag.glsl";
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

	/** Binding camera uniform */
	glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
	GLuint viewLoc = glGetUniformLocation(shaderProgram, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader

	glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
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