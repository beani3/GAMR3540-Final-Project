/** @filename renderer.hpp */
#pragma once
#include <glm/glm.hpp>
#include "windows/window.hpp"
#include <vector>
#include <glad/glad.h>
#include <filesystem>
#include <entt/entt.hpp>

using Scene = entt::registry;

struct Vertex {
	glm::vec4 colour; //!< RGBA colour of the vertex
	glm::vec2 position; //!< Position of the vertex in 2D space
	glm::vec2 uv; //!< Texture coordinates for the vertex
};

struct TextureDescription {
	const char* src{ "" };
	int width{ 256 };
	int height{ 256 };
	int channels{ 4 };
};

class Renderer {
public:
	Renderer(); //!< Default Ctor
	~Renderer(); //!< Default Dstor
	void onRender(Scene& scene); //!< Scene contains camera and quads
	// void drawQuad(); //!< Draws a quad using the vertex data stored in the CPU vertex buffer
	// void drawQuadSSBO(); //!< Draws a quad using the vertex data stored in the GPU-side SSBO
	void drawTexturedQuad(); //!< Draws a textured quad using the vertex data stored in the GPU-side SSBO, with texture coordinates and texture handle
	GLuint CompileShader(GLuint shaderObj, const std::filesystem::path& src, GLuint shaderType);
	GLuint loadTexture(TextureDescription texDesc);
	GLuint64 getHandle(GLuint texture);
private:
	void begin();
	void end();
	void flush();
	void drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col);
	void drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col, uint64_t texHandle);

private:
	std::vector<Vertex> m_cpuVertBuffer; //!< Stores vertex data passed in from SSBO
	std::vector<uint64_t> m_textureHandles; //!< Stores texture handles for bindless textures

	glm::vec2 m_quadVertices[4] {
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)		//!< Top-right
	};

	static const size_t s_batchSize{ 1024 }; //!< Limit to number of quads per batch
	static const size_t s_vertexCapacity{ 1024 * 4 }; //!< Limit to number of vertices per batch
	static const size_t s_textureCapacity{ 4096 }; //!< Limit to number of textures held by the renderer

	glm::vec4 m_defaultColour{ glm::vec4(1.0, 0.0, 0.0, 1.0) }; //!< Default colour for vertices
	uint64_t m_defaultTextureHandle{ 0 }; //!< Default texture handle for vertices (0 indicates no texture)
	GLuint m_defaultTexture{ 0 }; //!< Default texture
	GLuint m_shaderID{ 0 };
	GLuint m_fboID{ 0 };
	GLuint m_vertSsboID{ 0 };
	GLuint m_texSsboID{ 0 };
	GLuint m_uboID{ 0 };
	GLuint m_vaoID{ 0 };
};