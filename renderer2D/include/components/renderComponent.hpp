#pragma once
#include <glm/glm.hpp>

struct RenderComponent {
	glm::vec4 colour{ glm::vec4(.5f) };
	glm::vec2 uv{ glm::vec2(0.f, 1.f) };
	uint64_t textureHandle{ 0 };
	GLuint geometry{ 0 };
};