/** @filename renderer.hpp */
#pragma once
#include <glm/glm.hpp>
#include "core/scene.hpp"
#include "windows/window.hpp"
#include <vector>
#include <glad/glad.h>
#include <string>

struct Vertex {
	glm::vec4 colour;
	glm::vec2 position;
	glm::vec2 uv;
	uint64_t textureHandle;
};

class Renderer {
public:
	Renderer(); //!< Default Ctor
	~Renderer(); //!< Default Dstor
	void onRender(Scene scene); //!< Scene contains camera and quads
	void drawQuad();
private:
	bool CompileShader(GLuint shaderObj, std::string src, GLuint shaderType);
	void begin();
	void end();
	void flush();
	void drawQuad(glm::vec2 pos, glm::vec2 uv, glm::vec4 col);
	std::vector<Vertex> m_cpuVertBuffer; //!< Stores vertex data passed in from SSBO
	size_t m_shaderID{ 0 };
	size_t m_fboID{ 0 };
	size_t m_ssboID{ 0 };
	size_t m_uboID{ 0 };
	size_t m_vaoID{ 0 };
};