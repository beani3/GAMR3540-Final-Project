/**
 * @file prototype.cpp
 * @brief Implementation of the Prototype class which owns a simple scene and a renderer.
 *
 * The Prototype constructs a small demo scene (four quads), loads a default texture
 * and exposes simple lifecycle hooks used by the host application: rendering and per-frame updates.
 */

#include "prototype.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>

/**
 * @brief Construct a Prototype instance.
 *
 * Loads a default texture, acquires a bindless texture handle and builds the
 * initial demo scene by calling generateLevel().
 */
Prototype::Prototype() {

	TextureDescription defaultTexDesc = {
		.src = "./assets/textures/default_texture.png",
		.width = 512,
		.height = 512,
		.channels = 4
	};

	m_defaultTexture = m_renderer.loadTexture(defaultTexDesc); //!< Load default texture to ensure m_defaultTextureHandle is valid for use in shader
	m_defaultTextureHandle = m_renderer.getHandle(m_defaultTexture); //!< Get texture handle for bindless textures (not used in shader yet)

	generateLevel();
}

/**
 * @brief Render the current scene.
 *
 * Forwards the stored entt::registry scene to the renderer instance.
 */
void Prototype::onRender() {
	m_renderer.render(m_scene);
}

/**
 * @brief Per-frame update hook.
 *
 * Currently only updates internal timing state by calling tick(). This should
 * be invoked at the end of the application's update loop so delta time is
 * computed correctly for the next frame.
 */
void Prototype::onUpdate() {
	tick(); //!< Ensure this is at the bottom of the update loop to calculate delta time for the next frame
}

/**
 * @brief Create demo-level geometry and populate the scene with RenderComponents.
 *
 * Four quads are created and positioned around the origin. Each quad is given:
 * - 4 vertex positions (local 2D)
 * - 4 UV coordinates
 * - A vertex colour
 * - A bindless texture handle (obtained from the renderer)
 *
 * Notes:
 * - Vertex ordering is expected to be: [0] bottom-left, [1] bottom-right,
 *   [2] top-left, [3] top-right.
 * - TransformComponent usage is commented out for now.
 */
void Prototype::generateLevel() {

	glm::vec2 quadVertices[] = {
		{-0.25f, -0.3f},	//!< Bottom-left
		{0.25f, -0.3f},		//!< Bottom-right
		{-0.25f, 0.3f},		//!< Top-left
		{0.25f, 0.3f}		//!< Top-right
	};

	TextureDescription quadTexDesc = {
		.src = "./assets/textures/missing_texture.png",
		.width = 512,
		.height = 512,
		.channels = 4
	};

	GLuint quadTexture = m_renderer.loadTexture(quadTexDesc); //!< Load texture and get OpenGL texture ID
	GLuint quadHandle = m_renderer.getHandle(quadTexture); //!< Get texture handle for bindless textures (not used in shader yet)

	m_quad = m_scene.create();
	{
		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad);

		renderComp.vertices[0] = quadVertices[0];
		renderComp.vertices[0] -= 0.5f;
		renderComp.vertices[1] = quadVertices[1];
		renderComp.vertices[1] -= 0.5f;
		renderComp.vertices[2] = quadVertices[2];
		renderComp.vertices[2] -= 0.5f;
		renderComp.vertices[3] = quadVertices[3];
		renderComp.vertices[3] -= 0.5f;

		renderComp.uvs[0] = { 1.f, 1.f };
		renderComp.uvs[1] = { 1.f, 0.f };
		renderComp.uvs[2] = { 0.f, 1.f };
		renderComp.uvs[3] = { 0.f, 0.f };

		renderComp.colour = m_defaultColour; //!< Set default colour for the quad (not set up in shader yet)

		renderComp.textureHandle = quadHandle; //!< Set default colour for the quad (not set up in shader yet)
		
		//auto& transformComp = m_scene.emplace<TransformComponent>(m_quad);

		//transformComp.translation = glm::vec2(5.f, 5.f);
		//transformComp.rotation = 45.f;
		//transformComp.scale = glm::vec2(2.f, 2.f);	
		//transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale
	}

	m_quad2 = m_scene.create();
	{
		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad2);

		renderComp.vertices[0] = quadVertices[0];
		renderComp.vertices[0] += 0.5f;
		renderComp.vertices[1] = quadVertices[1];
		renderComp.vertices[1] += 0.5f;
		renderComp.vertices[2] = quadVertices[2];
		renderComp.vertices[2] += 0.5f;
		renderComp.vertices[3] = quadVertices[3];
		renderComp.vertices[3] += 0.5f;

		renderComp.uvs[0] = { 1.f, 1.f };
		renderComp.uvs[1] = { 1.f, 0.f };
		renderComp.uvs[2] = { 0.f, 1.f };
		renderComp.uvs[3] = { 0.f, 0.f };

		renderComp.colour = m_defaultColour; //!< Set default colour for the quad (not set up in shader yet)

		renderComp.textureHandle = quadHandle; //!< Set texture handle for the quad (not used in shader yet)

		//auto& transformComp = m_scene.emplace<TransformComponent>(m_quad2);

		//transformComp.translation = glm::vec2(5.f, 5.f);
		//transformComp.rotation = 45.f;
		//transformComp.scale = glm::vec2(2.f, 2.f);
		//transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale
	}

	m_quad3 = m_scene.create();
	{
		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad3);

		renderComp.vertices[0] = quadVertices[0];
		renderComp.vertices[0].x -= 0.5f;
		renderComp.vertices[0].y += 0.5f;
		renderComp.vertices[1] = quadVertices[1];
		renderComp.vertices[1].x -= 0.5f;
		renderComp.vertices[1].y += 0.5f;
		renderComp.vertices[2] = quadVertices[2];
		renderComp.vertices[2].x -= 0.5f;
		renderComp.vertices[2].y += 0.5f;
		renderComp.vertices[3] = quadVertices[3];
		renderComp.vertices[3].x -= 0.5f;
		renderComp.vertices[3].y += 0.5f;

		renderComp.uvs[0] = { 1.f, 1.f };
		renderComp.uvs[1] = { 1.f, 0.f };
		renderComp.uvs[2] = { 0.f, 1.f };
		renderComp.uvs[3] = { 0.f, 0.f };

		renderComp.colour = m_defaultColour; //!< Set default colour for the quad (not set up in shader yet)

		renderComp.textureHandle = m_defaultTextureHandle; //!< Set texture handle for the quad (not used in shader yet)

		//auto& transformComp = m_scene.emplace<TransformComponent>(m_quad2);

		//transformComp.translation = glm::vec2(5.f, 5.f);
		//transformComp.rotation = 45.f;
		//transformComp.scale = glm::vec2(2.f, 2.f);
		//transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale
	}

	m_quad4 = m_scene.create();
	{
		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad4);

		renderComp.vertices[0] = quadVertices[0];
		renderComp.vertices[0].x += 0.5f;
		renderComp.vertices[0].y -= 0.5f;
		renderComp.vertices[1] = quadVertices[1];
		renderComp.vertices[1].x += 0.5f;
		renderComp.vertices[1].y -= 0.5f;
		renderComp.vertices[2] = quadVertices[2];
		renderComp.vertices[2].x += 0.5f;
		renderComp.vertices[2].y -= 0.5f;
		renderComp.vertices[3] = quadVertices[3];
		renderComp.vertices[3].x += 0.5f;
		renderComp.vertices[3].y -= 0.5f;

		renderComp.uvs[0] = { 1.f, 1.f };
		renderComp.uvs[1] = { 1.f, 0.f };
		renderComp.uvs[2] = { 0.f, 1.f };
		renderComp.uvs[3] = { 0.f, 0.f };

		renderComp.colour = glm::vec4(1.f, 0.f, 0.f, 1.f); //!< Set default colour for the quad (not set up in shader yet)

		renderComp.textureHandle = m_defaultTextureHandle; //!< Set texture handle for the quad (not used in shader yet)

		//auto& transformComp = m_scene.emplace<TransformComponent>(m_quad2);

		//transformComp.translation = glm::vec2(5.f, 5.f);
		//transformComp.rotation = 45.f;
		//transformComp.scale = glm::vec2(2.f, 2.f);
		//transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale
	}
}

/**
 * @brief Update per-frame timing values.
 *
 * Updates m_currentFrame, computes m_deltaTime and stores the time for the next tick.
 * Uses GLFW's glfwGetTime() to retrieve a high-resolution time value in seconds.
 */
void Prototype::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}