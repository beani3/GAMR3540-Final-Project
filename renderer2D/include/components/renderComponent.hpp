#pragma once
#include <glm/glm.hpp>

struct RenderComponent {
	glm::vec4 colour;
	glm::vec2 startUV;
	glm::vec2 endUV;
	uint32_t textureHandle;
};