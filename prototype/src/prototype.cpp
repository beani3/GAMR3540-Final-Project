/**
 * @file prototype.cpp
 * @brief Implementation of the Prototype class which owns a simple scene and a renderer.
 *
 * The Prototype constructs a small demo scene (four quads), loads a default texture
 * and exposes simple lifecycle hooks used by the host application: rendering and per-frame updates.
 */

#include "prototype.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <components/physicsComponent.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <core/input.hpp>
#include <iostream>

/**
 * @brief Construct a Prototype instance.
 *
 * Loads a default texture, acquires a bindless texture handle and builds the
 * initial demo scene by calling generateLevel().
 */
Prototype::Prototype() {

	m_worldDef = b2DefaultWorldDef();
	m_worldID = b2CreateWorld(&m_worldDef);

	TextureDescription defaultTexDesc = {
		.src = "./assets/textures/default_texture.png",
		.width = 512,
		.height = 512,
		.channels = 4
	};

	m_defaultTexture = m_renderer.loadTexture(defaultTexDesc); //!< Load default texture to ensure m_defaultTextureHandle is valid for use in shader
	m_defaultTextureHandle = m_renderer.getHandle(m_defaultTexture); //!< Get texture handle for bindless textures (not used in shader yet)

	generateLevel();

	float aspectRatio = 1024.f / 800.f; //!< Assuming a fixed window size for orthographic projection
	m_camera.view = glm::mat4(1.f); //!< Identity view matrix (no transformation)
	m_camera.projection = glm::ortho(-aspectRatio, aspectRatio, -1.f, 1.f);

	GLuint viewLoc = glGetUniformLocation(m_renderer.getShaderID(), "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(m_camera.view)); //!< Set the view matrix uniform in the shader

	GLuint projLoc = glGetUniformLocation(m_renderer.getShaderID(), "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(m_camera.projection)); //!< Set the projection matrix uniform in the shader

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
	handleInput();	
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
		glm::vec2 pos = { 0.f, 0.f };
		glm::vec2 size = { 0.4f, 0.4f };

		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad);

		renderComp.pos = { pos.x, pos.y };
		renderComp.halfExtent = size * 0.5f;

		renderComp.colour = m_defaultColour;

		renderComp.textureHandle = m_defaultTextureHandle;

		auto& transformComp = m_scene.emplace<TransformComponent>(m_quad);

		transformComp.translation = glm::vec2(-0.5f, 0.f);
		transformComp.rotation = glm::radians(0.f);
		transformComp.scale = glm::vec2(1.5f);
		transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale

		auto& physicsComp = m_scene.emplace<PhysicsComponent>(m_quad);

		physicsComp.bodyDef = b2DefaultBodyDef();
		physicsComp.bodyDef.type = b2_dynamicBody;
		physicsComp.bodyDef.position = { pos.x, pos.y };
		physicsComp.id = b2CreateBody(m_worldID, &physicsComp.bodyDef);

		b2Polygon rigidBody = b2MakeBox(renderComp.halfExtent.x, renderComp.halfExtent.y);

		physicsComp.shapeDef = b2DefaultShapeDef();
		physicsComp.shapeDef.density = 1.f;
		physicsComp.shapeDef.material.friction = 0.f;

		b2CreatePolygonShape(physicsComp.id, &physicsComp.shapeDef, &rigidBody);
	}

	m_quad2 = m_scene.create();
	{
		glm::vec2 pos = { 0.f, 0.f };
		glm::vec2 size = { 0.4f, 0.4f };

		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad2);

		renderComp.pos = { pos.x, pos.y };
		renderComp.halfExtent = size * 0.5f;

		renderComp.colour = m_defaultColour;

		renderComp.textureHandle = quadHandle;

		auto& transformComp = m_scene.emplace<TransformComponent>(m_quad2);

		transformComp.translation = glm::vec2(0.5f, 0.f);
		transformComp.rotation = glm::radians(45.f);
		transformComp.scale = glm::vec2(1.f);
		transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale

		auto& physicsComp = m_scene.emplace<PhysicsComponent>(m_quad2);

		physicsComp.bodyDef = b2DefaultBodyDef();
		physicsComp.bodyDef.type = b2_dynamicBody;
		physicsComp.bodyDef.position = { pos.x, pos.y };
		physicsComp.id = b2CreateBody(m_worldID, &physicsComp.bodyDef);

		b2Polygon rigidBody = b2MakeBox(renderComp.halfExtent.x, renderComp.halfExtent.y);

		physicsComp.shapeDef = b2DefaultShapeDef();
		physicsComp.shapeDef.density = 1.f;
		physicsComp.shapeDef.material.friction = 0.f;

		b2CreatePolygonShape(physicsComp.id, &physicsComp.shapeDef, &rigidBody);
	}

	m_cameraEntt = m_scene.create();
	auto& transformComp = m_scene.emplace<TransformComponent>(m_cameraEntt);
}

void Prototype::handleInput() {

	auto& transformComp = m_scene.get<TransformComponent>(m_quad);
	auto& cameraTransform = m_scene.get<TransformComponent>(m_cameraEntt);
	
	if (InputSystem::get().isKeyPressed(GLFW_KEY_W)) {
		inputVec.y += 1.0f;
	} 
	else if (InputSystem::get().isKeyReleased(GLFW_KEY_W)) {
		inputVec.y -= 1.0f;
	} 
	if (InputSystem::get().isKeyPressed(GLFW_KEY_A)) {
		inputVec.x -= 1.0f;
	}
	else if (InputSystem::get().isKeyReleased(GLFW_KEY_A)) {
		inputVec.x += 1.0f;
	}
	if (InputSystem::get().isKeyPressed(GLFW_KEY_S)) {
		inputVec.y -= 1.0f;
	}
	else if (InputSystem::get().isKeyReleased(GLFW_KEY_S)) {
		inputVec.y += 1.0f;
	}
	if (InputSystem::get().isKeyPressed(GLFW_KEY_D)) {
		inputVec.x += 1.0f;
	}
	else if (InputSystem::get().isKeyReleased(GLFW_KEY_D)) {
		inputVec.x -= 1.0f;
	}
	InputSystem::get().m_keyStates.clear(); //!< Prevents stuck input register

	m_velocity = inputVec * 1.0f * m_deltaTime;
	transformComp.translation += m_velocity;

	transformComp.recalc();
	cameraTransform.recalc(transformComp.transform);

	m_camera.updateView(cameraTransform.transform); //!< Update camera view matrix based on the camera entity's transform
	GLuint viewLoc = glGetUniformLocation(m_renderer.getShaderID(), "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(m_camera.view)); //!< Update the view matrix uniform in the shader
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