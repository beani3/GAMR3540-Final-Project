#pragma once
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>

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
	/*	glm::mat4 t = glm::translate(glm::mat4(1.f), translation);
		glm::mat4 r = glm::rotate(glm::mat3(1.f), glm::radians(rotation));
		glm::mat4 s = glm::scale(glm::mat4(1.f), scale);
		transform = t * r * s;*/
	}
};