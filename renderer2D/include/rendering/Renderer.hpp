/** @filename renderer.hpp */
#pragma once
#include <glm/glm.hpp>
#include "core/scene.hpp"
#include "windows/window.hpp"
#include <vector>
#include <glad/glad.h>
#include <filesystem>

struct Vertex {
	glm::vec4 colour; //!< RGBA colour of the vertex
	glm::vec2 position; //!< Position of the vertex in 2D space
	glm::vec2 uv; //!< Texture coordinates for the vertex
	uint64_t textureHandle; //!< Handle to the texture associated with the vertex (if any)
	uint64_t padding; //!< Padding to ensure struct is rounded to 16-byte boundary for optimal GPU access
};

struct TextureDescription {
	uint32_t width{ 0 }; //!< Texture width in pixels
	uint32_t height{ 0 }; //!< Texture height in pixels
	uint32_t channels{ 0 }; //!< Number of channels in the texture (e.g. 3 for RGB, 4 for RGBA)
	uint32_t wrapMethod{ 0 }; //!< Texture wrapping method (e.g. GL_REPEAT, GL_CLAMP_TO_EDGE)
};

class Renderer {
public:
	Renderer(); //!< Default Ctor
	~Renderer(); //!< Default Dstor
	void onRender(Scene& scene); //!< Scene contains camera and quads
	void drawQuad(); //!< Draws a quad using the vertex data stored in the CPU vertex buffer
	void drawQuadSSBO(); //!< Draws a quad using the vertex data stored in the GPU-side SSBO
	void drawTexturedQuad(); //!< Draws a textured quad using the vertex data stored in the GPU-side SSBO, with texture coordinates and texture handle
private:
	void begin();
	void end();
	void flush();
	void drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col);
	void drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col, uint64_t texHandle);
	bool CompileShader(GLuint shaderObj, const std::filesystem::path& src, GLuint shaderType);
private:
	std::vector<Vertex> m_cpuVertBuffer; //!< Stores vertex data passed in from SSBO
	glm::vec4 m_defaultColour{ glm::vec4(1.0, 0.0, 0.0, 1.0) }; //!< Default colour for vertices
	uint64_t m_defaultTextureHandle{ 0 }; //!< Default texture handle for vertices (0 indicates no texture)
	size_t m_shaderID{ 0 };
	size_t m_fboID{ 0 };
	size_t m_ssboID{ 0 };
	size_t m_uboID{ 0 };
	size_t m_vaoID{ 0 };
};