#include "finalProject.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <components/physicsComponent.hpp>
#include <windows/window.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <core/input.hpp>
#include <iostream>

FinalProject::FinalProject() {
	
	m_worldDef = b2DefaultWorldDef();
	m_worldDef.gravity = {0.0f, -1.f};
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

void FinalProject::onRender() {
	m_renderer.render(m_scene);
}

void FinalProject::onUpdate() {
	m_subStep = 4;
	b2World_Step(m_worldID, m_deltaTime, m_subStep);

	//auto& physicsComp = m_scene.get<PhysicsComponent>(m_player);
	//glm::vec2 pos = glm::vec2(b2Body_GetPosition(physicsComp.id).x, b2Body_GetPosition(physicsComp.id).y);
	//std::cout << "x: " << pos.x << " y: " << pos.y << std::endl;

	handleInput();

	tick(); //!< Ensure this is at the bottom of the update loop to calculate delta time for the next frame
}

void FinalProject::generateLevel() {
	
	b2BodyDef groundDef = b2DefaultBodyDef();
	groundDef.position = { 0.f, -2.75f };
	b2BodyId groundID = b2CreateBody(m_worldID, &groundDef);
	b2Polygon groundBox = b2MakeBox(50.f, 1.f);
	b2ShapeDef groundShapeDef = b2DefaultShapeDef();
	b2CreatePolygonShape(groundID, &groundShapeDef, &groundBox);

	m_player = m_scene.create();
	{
		glm::vec2 pos = { 0.f, 0.f };
		glm::vec2 size = { 0.4f, 0.4f };

		auto& renderComp = m_scene.emplace<RenderComponent>(m_player);

		renderComp.pos = { pos.x, pos.y };
		renderComp.halfExtent = size * 0.5f;

		renderComp.colour = m_defaultColour;

		renderComp.textureHandle = m_defaultTextureHandle;

		auto& transformComp = m_scene.emplace<TransformComponent>(m_player);

		transformComp.translation = glm::vec2(0.f, 0.75f);
		transformComp.rotation = glm::radians(0.f);
		transformComp.scale = glm::vec2(1.f);
		transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale

		auto& physicsComp = m_scene.emplace<PhysicsComponent>(m_player);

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

void FinalProject::handleInput() {

	auto& transformComp = m_scene.get<TransformComponent>(m_player);
	auto& renderComp = m_scene.get<RenderComponent>(m_player);
	auto& cameraTransform = m_scene.get<TransformComponent>(m_cameraEntt);

	if (InputSystem::get().isKeyPressed(GLFW_KEY_A)) {
		inputVec.x -= 1.0f;
	}
	else if (InputSystem::get().isKeyReleased(GLFW_KEY_A)) {
		inputVec.x += 1.0f;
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
	
	if (transformComp.translation.x - renderComp.halfExtent.x * 2.f > m_bounds) {
		cameraTransform.translation = glm::vec2(m_bounds + 2.f, 0.f); //!< Lerp between current and new camera position
		m_bounds += 3.f; //!< +3 as its world space screen width and split into thirds.

		/**
		 * (-1, 1) --- (0, 1) --- (1, 1)
		 *   |			 |			 |
		 *	 |			 |			 |
		 *	 |			 |			 |
		 * (-1, 0) --- (0, 0) --- (1, 0)
		 *   |			 |			 |
		 *   |			 |			 |
		 *   |			 |			 |
		 * (-1, -1) -- (0, -1) -- (1, -1)
		 */
	}

	m_camera.updateView(cameraTransform.transform);
	cameraTransform.recalc();

	GLuint viewLoc = glGetUniformLocation(m_renderer.getShaderID(), "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(m_camera.view)); //!< Set the view matrix uniform in the shader

	GLuint projLoc = glGetUniformLocation(m_renderer.getShaderID(), "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(m_camera.projection)); //!< Set the projection matrix uniform in the shader
}

void FinalProject::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}