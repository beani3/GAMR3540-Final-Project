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
	 //glViewport(0, 0, 1024, 800); //!< Set viewport to match window dimensions
	
	/************************************
	 * Vertex data SSBO setup
	 ***********************************/

	//glm::vec2 uvs[] = {
	//	glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
	//	glm::vec2(0.25f, -0.3f),	//!< Bottom-right
	//	glm::vec2(-0.25f, 0.3f),	//!< Top-left
	//	glm::vec2(0.25f, 0.3f)		//!< Top-right
	//};

	///** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
	//for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
	//	m_cpuVertBuffer.push_back({
	//		.colour = m_defaultColour,
	//		.position = m_quadVertices[i],
	//		.uv = uvs[i],
	//	});
	//}

	/** Bind VAO */
	glCreateVertexArrays(1, &m_vaoID);
	glBindVertexArray(m_vaoID);

	m_cpuVertBuffer.resize(s_vertexCapacity);
	glCreateBuffers(1, &m_vertSsboID);
	glNamedBufferStorage(m_vertSsboID, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data(), GL_DYNAMIC_STORAGE_BIT);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_vertSsboID); //!< Bind VBO to SSBO binding point 0 for shader access

	/************************************
	 * Texture handle SSBO setup
	 ***********************************/

	TextureDescription quadTexDesc = {
		.src = "./assets/textures/missing_texture.png",
		.width = 512,
		.height = 512,
		.channels = 4
	};

	m_textureHandles.resize(s_textureCapacity);

	m_defaultTexture = loadTexture(quadTexDesc); //!< Load texture and get OpenGL texture ID
	m_defaultTextureHandle = getHandle(m_defaultTexture); //!< Get texture handle for bindless textures (not used in shader yet)
	m_textureHandles[0] = (m_defaultTextureHandle); //!< Store texture handle for later use (not used in shader yet)

	glCreateBuffers(1, &m_texSsboID);
	glNamedBufferStorage(m_texSsboID, sizeof(uint64_t) * m_textureHandles.size(), (const void*)m_textureHandles.data(), 0);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, m_texSsboID); //!< Bind VBO to SSBO binding point 1 for shader access

	/** Bind Vertex Shader */
	GLuint vs = 0;
	const std::filesystem::path vsSrc = "./assets/shaders/texturedQuadVert.glsl";
	vs = CompileShader(vs, vsSrc, GL_VERTEX_SHADER);

	/** Bind Fragment Shader */
	GLuint fs = 0;
	const std::filesystem::path fsSrc = "./assets/shaders/texturedQuadFrag.glsl";
	fs = CompileShader(fs, fsSrc, GL_FRAGMENT_SHADER);

	/** Create shader program and attach VS and FS */
	m_shaderID = glCreateProgram();
	glAttachShader(m_shaderID, vs);
	glAttachShader(m_shaderID, fs);
	glLinkProgram(m_shaderID);

	glUseProgram(m_shaderID);

	//glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
	//GLuint viewLoc = glGetUniformLocation(m_shaderID, "view");
	//glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader

	//glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
	//GLuint projLoc = glGetUniformLocation(m_shaderID, "projection");
	//glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader
}

Renderer::~Renderer() {
	
}

void Renderer::render(Scene& scene) {
	
	begin();
	
	auto view = scene.view<RenderComponent>(); //!< Get all entities with a RenderComponent
	view.each([&](auto& renderComp) {
	
		/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
		for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
			m_cpuVertBuffer.push_back({
				.colour = renderComp.colour,
				.position = renderComp.vertices[i],
				.uv = renderComp.uvs[i],
			});
		}
	
		m_textureHandles.push_back(renderComp.textureHandle); //!< Store texture handle for later use (not used in shader yet)
		
		if (m_cpuVertBuffer.size() >= s_vertexCapacity || m_textureHandles.size() >= s_textureCapacity) {
			flush(); //!< Flush the batch if vertex or texture capacity is exceeded
		}
	});

	end();
}

void Renderer::begin() {

	glClearColor(0.f, 0.f, 0.1f, 1.f); //!< Set clear color to a dark blue shade
	glClear(GL_COLOR_BUFFER_BIT); //!< Clear the screen to prepare for rendering
	glViewport(0, 0, 1024, 800); //!< Set viewport to match window dimensions

	glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
	GLuint viewLoc = glGetUniformLocation(m_shaderID, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader

	glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
	GLuint projLoc = glGetUniformLocation(m_shaderID, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader
}

void Renderer::flush() {

	glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data()); //!< Update vertex data in SSBO with CPU vertex buffer
	glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(uint64_t) * m_textureHandles.size(), (const void*)m_textureHandles.data()); //!< Update texture handle data in SSBO with CPU texture handle buffer

	/** Bind VAO */
	glBindVertexArray(m_vaoID);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, m_cpuVertBuffer.size()); //!< Draw the quad using the vertex data from the SSBO
	//glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); //!< Draw the quad using the vertex data from the SSBO
}

void Renderer::end() {
	flush(); //!< Ensure any remaining batches are flushed after rendering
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

GLuint Renderer::loadTexture(TextureDescription texDesc) {
	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	/** Setting texture parameters */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	/** Load data of texture */
	unsigned char* data = stbi_load(texDesc.src, &texDesc.width, &texDesc.height, &texDesc.channels, 4);
	if (data) {
		glTexImage2D(GL_TEXTURE_2D,0, GL_RGBA, texDesc.width, texDesc.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		throw std::runtime_error("Failed to load texture");
	}
	stbi_image_free(data);
	return texture;
}

GLuint64 Renderer::getHandle(GLuint texture) {
	GLuint64 handle = 0;
	handle = glGetTextureHandleARB(texture); //!< Get texture handle for bindless textures (not used in shader yet)
	glMakeTextureHandleResidentARB(handle); //!< Make texture handle resident for shader access (not used in shader yet)
	return handle;
}

//void Renderer::drawQuad() {
//	glm::vec2 vertices[] = {
//		glm::vec2(-0.5f, -0.5f),	//!< Bottom-left
//		glm::vec2(0.5f, -0.5f),		//!< Bottom-right
//		glm::vec2(-0.5f, 0.5f),		//!< Top-left
//		glm::vec2(0.5f, 0.5f)		//!< Top_right
//	};
//
//	GLuint vbo; //!< Create VBO
//	glCreateBuffers(1, &vbo);
//	glNamedBufferStorage(vbo, sizeof(glm::vec2) * 4, vertices, GL_DYNAMIC_STORAGE_BIT); //!< 4 is number of vec2 in vertex array
//
//	GLuint vao; //!< Create VAO
//	glCreateVertexArrays(1, &vao);
//	/**
//	 * First 0 references the binding point of VAO.
//	 * Second 0 indicates the offset
//	 * Final value of 2 is the stride
//	 */
//	glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(float) * 2); //!< 2 is referencing the stride
//	glEnableVertexArrayAttrib(vao, 0);
//	glVertexArrayAttribFormat(vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
//	glVertexArrayAttribBinding(vao, 0, 0);
//	glBindVertexArray(vao);
//
//	/** Bind Vertex Shader */
//	GLuint vs, fs, shaderProgram;
//	const std::filesystem::path vsSrc = "./assets/shaders/quadVert.glsl";
//	std::fstream vsHandle(vsSrc.c_str(), std::ios::in);
//
//	std::stringstream sStream;
//	sStream << vsHandle.rdbuf();
//	vsHandle.close();
//
//	vs = glCreateShader(GL_VERTEX_SHADER);
//	if (vs == 0) {
//		throw std::runtime_error("failed to create shader");
//	}
//	std::string tmp = sStream.str();
//	const GLchar* source = tmp.c_str();
//
//	glShaderSource(vs, 1, &source, 0);
//	glCompileShader(vs);
//
//	/** Bind Fragment Shader */
//	const std::filesystem::path fsSrc = "./assets/shaders/quadFrag.glsl";
//	std::fstream fsHandle(fsSrc.c_str(), std::ios::in);
//
//	std::stringstream sStream_;
//	sStream_ << fsHandle.rdbuf();
//	fsHandle.close();
//
//	fs = glCreateShader(GL_FRAGMENT_SHADER);
//	if (fs == 0) {
//		throw std::runtime_error("failed to create shader");
//	}
//	std::string tmp_ = sStream_.str();
//	const GLchar* source_ = tmp_.c_str();
//
//	glShaderSource(fs, 1, &source_, 0);
//	glCompileShader(fs);
//
//	/** Create shader program and attach VS and FS */
//	shaderProgram = glCreateProgram();
//	glAttachShader(shaderProgram, vs);
//	glAttachShader(shaderProgram, fs);
//	glLinkProgram(shaderProgram);
//
//	glUseProgram(shaderProgram);
//
//	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); //!< Draw the quad using the vertex data from the VBO
//}

//void Renderer::drawQuadSSBO() {
//	/** Bind Vertex Shader */
//	GLuint vs = 0;
//	const std::filesystem::path vsSrc = "./assets/shaders/quadPVPVert.glsl";
//	vs = CompileShader(vs, vsSrc, GL_VERTEX_SHADER);
//
//	/** Bind Fragment Shader */
//	GLuint fs = 0;
//	const std::filesystem::path fsSrc = "./assets/shaders/quadPVPFrag.glsl";
//	fs = CompileShader(fs, fsSrc, GL_FRAGMENT_SHADER);
//
//	/** Create shader program and attach VS and FS */
//	GLuint shaderProgram = 0;
//	shaderProgram = glCreateProgram();
//	glAttachShader(shaderProgram, vs);
//	glAttachShader(shaderProgram, fs);
//	glLinkProgram(shaderProgram);
//
//	glUseProgram(shaderProgram);
//
//	/** Binding camera uniform */
//	glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
//	GLuint viewLoc = glGetUniformLocation(shaderProgram, "view");
//	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader
//
//	glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
//	GLuint projLoc = glGetUniformLocation(shaderProgram, "projection");
//	glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader
//}

void Renderer::drawTexturedQuad() {

	/** Bind Vertex Shader */



}

/** Overloaded drawQuad function that takes in vertex attributes directly */ 
void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col) {

}

/** Overloaded drawQuad function that takes in vertex attributes directly, with an additional texture handle parameter */ 
void Renderer::drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col, uint64_t texHandle) {

}