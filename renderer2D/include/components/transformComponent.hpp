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
		float rad = glm::radians(rotation); //!< Convert rotation from degrees to radians for glm functions

		glm::mat3 t = glm::mat3(1.f); //!< Identity matrix for translation
		t[2] = glm::vec3(translation, 1.f); //!< Set translation in the last column of the matrix

		glm::mat3 r = glm::mat3(
			cos(rad),	sin(rad),	0.f,
			-sin(rad),	cos(rad),	0.f,
			0.f,		0.f,		1.f
		);

		glm::mat3 s = glm::mat3(1.0f); //!< Identity matrix for scale
		s[0][0] = scale.x;
		s[1][1] = scale.y;

		transform = t * r * s;
	}
};