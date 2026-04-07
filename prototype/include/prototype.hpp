#pragma once
#include <glm/glm.hpp>
#include <entt/entt.hpp>
#include <core/scene.hpp>
#include <rendering/Renderer.hpp>

class Prototype {
public:
	Prototype();
	~Prototype();
private:
	void onRender();
	void onUpdate();
	void generateLevel();
private:
	Scene m_scene; //!< The scene containing all entities and components for the prototype
	Renderer m_renderer; //!< The renderer responsible for drawing the scene
	/** Scene entities */
	entt::entity m_camera{ entt::null }; //!< An entity representing the camera in the scene
	entt::entity m_quad{ entt::null }; //!< An entity representing a quad in the scene
};