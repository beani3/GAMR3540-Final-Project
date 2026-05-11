#pragma once
#include <glm/glm.hpp>
#include <rendering/Renderer.hpp>

/**
 * @file prototype.hpp
 * @brief Small prototype application wrapper that owns a scene and renderer.
 *
 * The Prototype class is responsible for creating a minimal scene composed
 * of quads and exposing simple lifecycle hooks used by the host application.
 */
class Prototype {
public:
	/**
	 * @brief Construct a Prototype instance.
	 *
	 * Loads a default texture and builds the initial scene (calls generateLevel).
	 */
	Prototype();

	/** @brief Default destructor. */
	~Prototype() = default;

	/**
	 * @brief Render the current scene using the owned renderer.
	 *
	 * This forwards the scene to `Renderer::render`.
	 */
	void onRender();

private:
	/**
	 * @brief Per-frame update logic.
	 *
	 * Intended to be called by the application's update loop.
	 */
	void onUpdate();

	/** @brief Create demo level / scene entities. */
	void generateLevel();

	/** @brief Update frame timing (delta time / current frame). */
	void tick();

private:
	Renderer m_renderer; //!< The renderer responsible for drawing the scene

	/**
	 * @brief The entt registry that holds entities and components for the prototype.
	 */
	Scene m_scene;

	/** @brief Default vertex colour used when populating RenderComponent instances. */
	glm::vec4 m_defaultColour{ glm::vec4(1.0) };

	/** @brief Default bindless texture handle (0 = none). */
	uint64_t m_defaultTextureHandle{ 0 };

	/** Scene entities used in the prototype. */
	entt::entity m_camera{ entt::null }; //!< Camera entity (placeholder)
	entt::entity m_quad{ entt::null }; //!< First quad entity
	entt::entity m_quad2{ entt::null }; //!< Second quad entity
	entt::entity m_quad3{ entt::null }; //!< Third quad entity
	entt::entity m_quad4{ entt::null }; //!< Fourth quad entity

	/** Frame timing state. */
	float m_deltaTime{ 0.f };
	float m_currentFrame{ 0.f };
	float m_lastFrame{ 0.f };

	/** @brief Default OpenGL texture id loaded at startup. */
	GLuint m_defaultTexture{ 0 };
};