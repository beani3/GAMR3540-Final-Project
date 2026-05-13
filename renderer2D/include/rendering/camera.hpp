#pragma once
#include <glm/glm.hpp>

struct Camera {
	glm::mat4 view{ glm::mat4(1.0f) }; //!< 4x4 view matrix for 2D transformations (translation, rotation, scale)
	glm::mat4 projection{ glm::mat4(1.0f) }; //!< 4x4 projection matrix for 2D orthographic projection
};