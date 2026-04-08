#pragma once
#include <glm/glm.hpp>

struct TransformComponent {
	glm::mat3 transform{ glm::mat3(1.f) }; //!< Overall transform
	glm::vec2 translation{ glm::vec2(0.f) }; //!< Translation i.e. position
	float rotation{ 0.f }; //!< Rotation in degrees
	glm::vec2 scale{ glm::vec2(1.f) }; //!< Scale

	TransformComponent() = default; //!< Default Ctor

	/** Ctor with values */
	TransformComponent(const glm::vec2& t, float r, const glm::vec2& s) :
		translation(t),
		rotation(r),
		scale(s)
	{
		// recalc();
	}
};