#pragma once
#include <glm/glm.hpp>

struct RenderComponent {
	glm::vec4 colour{ glm::vec4(.5f) };
	glm::vec2 uv;
	uint64_t textureHandle;
	GLuint geometry{ 0 };
};