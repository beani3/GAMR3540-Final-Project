#pragma once
#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>

struct Camera {
	glm::mat4 view{ glm::mat4(1.f) }; //!< 4x4 view matrix for 2D transformations (translation, rotation, scale)
	glm::mat4 projection{ glm::mat4(1.f) }; //!< 4x4 projection matrix for 2D orthographic projection
	//glm::mat4 projection{ glm::ortho(0.f, 1024.f, 800.f, 0.f)}; //!< 4x4 projection matrix for 2D orthographic projection
};