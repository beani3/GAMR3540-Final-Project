#include "rendering/renderer.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include "windows/window.hpp"
#include <stdexcept>
#include <sstream>
#include <fstream>
#include <glm/ext/matrix_clip_space.hpp>
#include "stbImage/stb_image.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

/**
 * @brief Construct and initialise GL resources, SSBOs and shaders.
 *
 * The constructor creates SSBOs sized to the reserved CPU buffers, compiles
 * the vertex and fragment shaders and links them into a program used for
 * textured quad rendering. Shader objects are deleted after linking to avoid leaks.
 */
Renderer::Renderer() {
	glClearColor(0.f, 0.f, 0.f, 1.f); //!< Set clear colour

	/** Bind VAO */
	glCreateVertexArrays(1, &m_vaoID);
	glBindVertexArray(m_vaoID);

	/** Vertex data SSBO setup */
	m_cpuVertBuffer.reserve(s_vertexCapacity);
	glCreateBuffers(1, &m_vertSsboID);
	glNamedBufferStorage(m_vertSsboID, sizeof(Vertex) * m_cpuVertBuffer.capacity(), nullptr, GL_DYNAMIC_STORAGE_BIT);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_vertSsboID); //!< Bind VBO to SSBO binding point 0 for shader access

	m_textureHandles.reserve(s_textureCapacity);
	glCreateBuffers(1, &m_texSsboID);
	glNamedBufferStorage(m_texSsboID, sizeof(uint64_t) * m_textureHandles.capacity(), nullptr, GL_DYNAMIC_STORAGE_BIT);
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

	GLint isLinked = 0;
	glGetProgramiv(m_shaderID, GL_LINK_STATUS, (int*)&isLinked);
	if (isLinked == GL_FALSE)
	{
		GLint maxLength = 0;
		glGetProgramiv(m_shaderID, GL_INFO_LOG_LENGTH, &maxLength);

		std::vector<GLchar> infoLog(maxLength);
		glGetProgramInfoLog(m_shaderID, maxLength, &maxLength, &infoLog[0]);
		std::cout << "Shader linking error: {0} " << std::string(infoLog.begin(), infoLog.end()) << std::endl;

		glDeleteProgram(m_shaderID);
		m_shaderID = 0;
	}

	/** We no longer need the separate shader objects once program is linked : */
	if (vs != 0) {
		if (m_shaderID != 0) glDetachShader(m_shaderID, vs);
		glDeleteShader(vs);
	}
	if (fs != 0) {
		if (m_shaderID != 0) glDetachShader(m_shaderID, fs);
		glDeleteShader(fs);
	}

	glUseProgram(m_shaderID);
}

/**
 * @brief Destructor releases GL resources owned by the Renderer.
 *
 * - Makes any tracked bindless texture handles non-resident via ARB_bindless_texture.
 * - Deletes SSBOs, UBO (if created), VAO and shader program.
 *
 * Note: GL textures themselves loaded by callers via `loadTexture` are not
 * deleted here (the caller owns the GLuint returned by `loadTexture`).
 */
Renderer::~Renderer() {
	// Make tracked bindless texture handles non-resident
	for (auto handle : m_textureHandles) {
		if (handle != 0) {
			glMakeTextureHandleNonResidentARB(handle);
		}
	}
	m_textureHandles.clear();

	glUseProgram(0); //!< Unbind program

	if (m_shaderID != 0) { //!< Delete GL program
		glDeleteProgram(m_shaderID);
		m_shaderID = 0;
	}

	if (m_vertSsboID != 0) { //!< Delete SSBOs / UBOs
		glDeleteBuffers(1, &m_vertSsboID);
		m_vertSsboID = 0;
	}
	if (m_texSsboID != 0) {
		glDeleteBuffers(1, &m_texSsboID);
		m_texSsboID = 0;
	}
	if (m_uboID != 0) {
		glDeleteBuffers(1, &m_uboID);
		m_uboID = 0;
	}

	if (m_vaoID != 0) { //!< Delete VAO
		glDeleteVertexArrays(1, &m_vaoID);
		m_vaoID = 0;
	}
}

/**
 * @brief Build batches from scene RenderComponent entries and draw.
 * @param scene entt registry containing RenderComponent instances
 *
 * Iterates all entities with a RenderComponent, copies vertex/uv/colour
 * data into the CPU vertex buffer and stores texture handles. When either
 * vertex or texture capacity is exceeded the current batch is flushed.
 */
void Renderer::render(Scene& scene) {
	begin();
	
	auto view = scene.view<RenderComponent, TransformComponent>(); //!< Get all entities with a RenderComponent
	view.each([&](auto& renderComp, auto& transformComp) {

		/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
		//!< Only working with quads so 4 vertices
		glm::vec2 vert;
		vert.x = renderComp.pos.x - renderComp.halfExtent.x;
		vert.y = renderComp.pos.y - renderComp.halfExtent.y;
		m_cpuVertBuffer.push_back({
			.colour = renderComp.colour, //!< Use default colour for now (not set up in RenderComponent yet)
			.position = glm::vec2(transformComp.transform * glm::vec3(vert, 1.f)) + renderComp.pos,
			.uv = renderComp.uvs[0],
		});

		vert.x = renderComp.pos.x - renderComp.halfExtent.x;
		vert.y = renderComp.pos.y + renderComp.halfExtent.y;
		m_cpuVertBuffer.push_back({
			.colour = renderComp.colour, //!< Use default colour for now (not set up in RenderComponent yet)
			.position = glm::vec2(transformComp.transform * glm::vec3(vert, 1.f)) + renderComp.pos,
			.uv = renderComp.uvs[1],
		});
		
		vert.x = renderComp.pos.x + renderComp.halfExtent.x;
		vert.y = renderComp.pos.y - renderComp.halfExtent.y;
		m_cpuVertBuffer.push_back({
			.colour = renderComp.colour, //!< Use default colour for now (not set up in RenderComponent yet)
			.position = glm::vec2(transformComp.transform * glm::vec3(vert, 1.f)) + renderComp.pos,
			.uv = renderComp.uvs[2],
		});

		vert.x = renderComp.pos.x + renderComp.halfExtent.x;
		vert.y = renderComp.pos.y + renderComp.halfExtent.y;
		m_cpuVertBuffer.push_back({
			.colour = renderComp.colour, //!< Use default colour for now (not set up in RenderComponent yet)
			.position = glm::vec2(transformComp.transform * glm::vec3(vert, 1.f)) + renderComp.pos,
			.uv = renderComp.uvs[3],
		});

		m_textureHandles.push_back(renderComp.textureHandle); //!< Store texture handle for later use
		
		if (m_cpuVertBuffer.size() >= s_vertexCapacity || m_textureHandles.size() >= s_textureCapacity) {
			flush(); //!< Flush the batch if vertex or texture capacity is exceeded
		}

	});

	end();
}

/** @brief Begin a new frame: clear CPU buffers and the GL color buffer. */
void Renderer::begin() {

	m_cpuVertBuffer.clear(); //!< Clear CPU-side vertex buffer for new frame
	m_textureHandles.clear(); //!< Clear texture handles for new frame

	glClear(GL_COLOR_BUFFER_BIT); //!< Clear the screen to prepare for rendering
	glViewport(0, 0, 1024, 800); //!< Set viewport to match window dimensions

	GLuint viewLoc = glGetUniformLocation(m_shaderID, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(m_camera.view)); //!< Set the view matrix uniform in the shader

	GLuint projLoc = glGetUniformLocation(m_shaderID, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(m_camera.projection)); //!< Set the projection matrix uniform in the shader
}

/**
 * @brief Upload current batch to GPU SSBOs and issue draw call(s).
 *
 * This function updates the SSBO contents and issues an instanced draw that
 * draws each quad as a triangle strip with 4 vertices per instance.
 */
void Renderer::flush() {

	glNamedBufferSubData(m_vertSsboID, 0, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data());
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_vertSsboID); //!< Bind VBO to SSBO binding point 0 for shader access

	glNamedBufferSubData(m_texSsboID, 0, sizeof(uint64_t) * m_textureHandles.size(), (const void*)m_textureHandles.data());
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, m_texSsboID); //!< Bind VBO to SSBO binding point 1 for shader access

	/** Bind VAO */
	glBindVertexArray(m_vaoID);

	glDrawArraysInstanced(GL_POINTS, 0, 4, m_cpuVertBuffer.size() / 4); //!< Draw the quads using instanced rendering
}

/** @brief Finish the frame by flushing any remaining buffered data. */
void Renderer::end() {
	flush(); //!< Ensure any remaining batches are flushed after rendering
}

/**
 * @brief Compile shader source from a file into a GL shader object.
 * @param shaderObj Returned shader object id on success.
 * @param src Filesystem path pointing to shader source.
 * @param shaderType GL shader type constant.
 * @return GLuint compiled shader object id.
 * @throws std::runtime_error if shader creation fails.
 *
 * On compilation errors the shader object is deleted and info log is printed.
 */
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

	GLint isCompiled = 0;
	glGetShaderiv(shaderObj, GL_COMPILE_STATUS, &isCompiled);
	if (isCompiled == GL_FALSE)
	{
		GLint maxLength = 0;
		glGetShaderiv(shaderObj, GL_INFO_LOG_LENGTH, &maxLength);

		std::vector<GLchar> infoLog(maxLength);
		glGetShaderInfoLog(shaderObj, maxLength, &maxLength, &infoLog[0]);
		std::cout << "Shader compile error: {0}" << std::string(infoLog.begin(), infoLog.end()) << std::endl;

		glDeleteShader(shaderObj);
		shaderObj = 0;
	}

	return shaderObj;
}

/**
 * @brief Load an image file and create an OpenGL 2D texture.
 * @param texDesc Descriptor containing path and expected format hints.
 * @return GLuint OpenGL texture id.
 * @throws std::runtime_error when image loading fails.
 */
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

/**
 * @brief Acquire a bindless texture handle and make it resident.
 * @param texture OpenGL texture id.
 * @return GLuint64 handle that can be passed to shaders.
 *
 * Note: Requires ARB_bindless_texture. The returned handle is tracked so the
 * destructor can make it non-resident on shutdown.
 */
GLuint64 Renderer::getHandle(GLuint texture) {
	GLuint64 handle = 0;
	handle = glGetTextureHandleARB(texture); //!< Get texture handle for bindless textures
	glMakeTextureHandleResidentARB(handle); //!< Make texture handle resident for shader access
	return handle;
}