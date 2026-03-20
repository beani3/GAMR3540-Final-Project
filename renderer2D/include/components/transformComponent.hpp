#pragma once
#include <glm/glm.hpp>

struct TransformComponent {
	glm::mat3 transform;
	glm::vec2 halfExtent;
	glm::vec2 position;
	float rotation;
};