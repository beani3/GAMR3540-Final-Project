#pragma once
#include <glm/glm.hpp>
#include <rendering/Renderer.hpp>

class Prototype {
public:
	Prototype();
	~Prototype() = default;
	void onRender();
private:
	void onUpdate();
	void generateLevel();
	void tick();
private:
	Renderer m_renderer; //!< The renderer responsible for drawing the scene
	Scene m_scene; //!< The scene containing all entities and components for the prototype
	/** Scene entities */
	entt::entity m_camera{ entt::null }; //!< An entity representing the camera in the scene
	entt::entity m_quad{ entt::null }; //!< An entity representing a quad in the scene
	entt::entity m_quad2{ entt::null }; //!< An entity representing a quad in the scene
	size_t m_quadCount{ 0 }; //!< The number of quads in the scene
	float m_deltaTime{ 0.f };
	float m_currentFrame{ 0.f };
	float m_lastFrame{ 0.f };
};