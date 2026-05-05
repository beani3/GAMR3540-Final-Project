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
		recalc();
	}

	void recalc() {
		glm::mat3 t = {
			1.f,			0.f,			0.f,
			0.f,			1.f,			0.f,
			translation.x,	translation.y,	1.f
		};

		glm::mat3 r = {
			cos(glm::radians(rotation)),	-sin(glm::radians(rotation)),	0.f,
			sin(glm::radians(rotation)),	cos(glm::radians(rotation)),	0.f,
			0.f,							0.f,							1.f
		};

		glm::mat3 s = {
			scale.x,	0.f,		0.f,
			0.f,		scale.y,	0.f,
			0.f,		0.f,		1.f
		};

		transform = t * r * s;
	}
};