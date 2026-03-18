#include "glm/glm.hpp"
#include <assets/shader.hpp>

struct Square {
	glm::vec2 position{ glm::vec2(0.f) };
	glm::vec2 size{ glm::vec2(1.f) };
	glm::vec3 colour{ glm::vec3(1.f) };

	Square() = default;

	Square(glm::vec2 pos, glm::vec2 size, glm::vec3 col) : 
		position(pos),
		size(size),
		colour(col)
	{}
};

struct Triangle {
	glm::vec2 position{ glm::vec2(0.f) };
	glm::vec2 size{ glm::vec2(1.f) };
	glm::vec3 colour{ glm::vec3(1.f) };

	Triangle() = default;

	Triangle(glm::vec2 pos, glm::vec2 size, glm::vec3 col) :
		position(pos),
		size(size),
		colour(col)
	{}
};

struct Circle {
	glm::vec2 position{ glm::vec2(0.f) };
	float radii{ 5.f };
	glm::vec3 colour{ glm::vec3(1.f) };

	Circle() = default;

	Circle(glm::vec2 pos, float r, glm::vec3 col) :
		position(pos),
		radii(r),
		colour(col)
	{
	}
};