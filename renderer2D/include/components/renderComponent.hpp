#pragma once
#include <glm/glm.hpp>

struct RenderComponent {
	glm::vec2 vertices[4];
	glm::vec2 uvs[4];
	glm::vec4 colour{ glm::vec4(1.f) };
	uint64_t textureHandle{ 0 };
};