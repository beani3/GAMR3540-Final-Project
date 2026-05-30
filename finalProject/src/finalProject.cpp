#include "finalProject.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <components/physicsComponent.hpp>
#include <components/animationComponent.hpp>
#include <windows/window.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <core/input.hpp>
#include <iostream>

FinalProject::FinalProject() {
	
	m_worldDef = b2DefaultWorldDef();
	m_worldDef.gravity = {0.0f, -9.81f};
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

	m_camera.view = glm::mat4(1.f); //!< Identity view matrix (no transformation)
	m_camera.projection = glm::ortho(-5.12f, 5.12f, -4.f, 4.f);
	//m_camera.projection = glm::ortho(-10.24f, 10.24f, -8.f, 8.f);
	//m_camera.projection = glm::ortho(-20.48f, 20.48f, -16.f, 16.f);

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

	auto& transformComp = m_scene.get<TransformComponent>(m_player);
	auto& physicsComp = m_scene.get<PhysicsComponent>(m_player);

	b2Vec2 bodyPos = b2Body_GetPosition(physicsComp.id);
	transformComp.translation = { bodyPos.x, bodyPos.y };
	transformComp.recalc();

	moveCamera();
	handleInput();
	handleAnimation();
	tick(); //!< Ensure this is at the bottom of the update loop to calculate delta time for the next frame
}

void FinalProject::generateLevel() {

	TextureDescription playerIdleTexDesc = {
		.src = "./assets/textures/player-spriteSheets/Tuxedo-Idle.png",
		.width = 192,
		.height = 16,
		.channels = 4
	};

	GLuint idleTex = m_renderer.loadTexture(playerIdleTexDesc);
	GLuint playerIdleTexHandle = m_renderer.getHandle(idleTex);


	TextureDescription platformTexDesc = {
		.src = "./assets/textures/missing_texture.png",
		.width = 512,
		.height = 512,
		.channels = 4
	};

	GLuint platformTex = m_renderer.loadTexture(platformTexDesc);
	GLuint platformTexHandle = m_renderer.getHandle(platformTex); 

	//m_sceneLoader.LoadScene(m_scene, "./assets/textures/kennyAsset/renderer-demo-map.json", m_worldID);

	m_player = m_scene.create();
	{
		glm::vec2 pos = { 0.f, 0.f };
		glm::vec2 size = { 0.5f, 0.5f };

		auto& animationComp = m_scene.emplace<AnimationComponent>(m_player);

		auto& renderComp = m_scene.emplace<RenderComponent>(m_player);

		renderComp.pos = { pos.x, pos.y };
		renderComp.halfExtent = size * 0.5f;

		renderComp.u = { 0.f, 1.f };
		renderComp.v = { 0.f, 1.f };

		renderComp.colour = m_defaultColour;
		//renderComp.colour = glm::vec4(1.f, 0.f, 0.f, 1.f);

		renderComp.textureHandle = playerIdleTexHandle;

		auto& physicsComp = m_scene.emplace<PhysicsComponent>(m_player);

		physicsComp.bodyDef = b2DefaultBodyDef();
		physicsComp.bodyDef.type = b2_dynamicBody;
		physicsComp.bodyDef.position = { -4.5f, 0.f };
		physicsComp.id = b2CreateBody(m_worldID, &physicsComp.bodyDef);

		b2Polygon rigidBody = b2MakeBox(renderComp.halfExtent.x, renderComp.halfExtent.y);

		physicsComp.shapeDef = b2DefaultShapeDef();
		physicsComp.shapeDef.density = 1.f;
		physicsComp.shapeDef.material.friction = 0.6f;

		b2CreatePolygonShape(physicsComp.id, &physicsComp.shapeDef, &rigidBody);

		auto& transformComp = m_scene.emplace<TransformComponent>(m_player);

		b2Vec2 bodyPos = b2Body_GetPosition(physicsComp.id);
		transformComp.translation = glm::vec2(bodyPos.x, bodyPos.y);
		transformComp.rotation = glm::radians(0.f);
		transformComp.scale = glm::vec2(1.f);
		transformComp.recalc(); //!< Recalculate transform matrix based on translation, rotation and scale
	}

	{
		glm::vec2 size{ 2.f, 5.f };
		Platform platform = {
			.colour = m_defaultColour,
			.pos = { -4.5f, -3.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 2.f, 0.5f };
		Platform platform = {
			.colour = m_defaultColour,
			.pos = { -0.1f, -3.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 2.f, 0.5f };
		Platform platform = {
			.colour = m_defaultColour,
			.pos = { 4.75f, -2.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 2.f, 6.f };
		Platform platform = {
			.colour = glm::vec4(0.f, 0.f, 1.f, 1.f),
			.pos = { 8.25f, 1.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle,
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 2.f, 3.f };
		Platform platform = {
			.colour = glm::vec4(0.f, 0.f, 1.f, 1.f),
			.pos = { 8.25f, -5.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 1.f, 0.5f };
		Platform platform = {
			.colour = glm::vec4(0.f, 0.f, 1.f, 1.f),
			.pos = { 10.5f, -3.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 1.f, 0.5f };
		Platform platform = {
			.colour = glm::vec4(0.f, 0.f, 1.f, 1.f),
			.pos = { 12.5f, -2.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 1.f, 0.5f };
		Platform platform = {
			.colour = glm::vec4(0.f, 0.f, 1.f, 1.f),
			.pos = { 14.f, -1.f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	{
		glm::vec2 size{ 14.f, 0.5f };
		Platform platform = {
			.colour = glm::vec4(1.f, 0.f, 0.f, 1.f),
			.pos = { 22.f, -0.5f },
			.halfExtent = size * 0.5f,
			.texHandle = platformTexHandle
			//!< Using default UVs so not include in platformer construction
		};

		m_platforms.push_back(platform);
	}

	for (int i = 0; i < m_platforms.size(); i++) {
		m_platform = m_scene.create();

		auto& renderComp = m_scene.emplace<RenderComponent>(m_platform);

		renderComp.colour = m_platforms[i].colour;
		renderComp.pos = { 0.f, 0.f };
		renderComp.halfExtent = m_platforms[i].halfExtent;
		renderComp.textureHandle = m_platforms[i].texHandle;

		auto& physicsComp = m_scene.emplace<PhysicsComponent>(m_platform);

		physicsComp.bodyDef = b2DefaultBodyDef();
		physicsComp.bodyDef.type = b2_staticBody;
		physicsComp.bodyDef.position = { m_platforms[i].pos.x, m_platforms[i].pos.y };
		physicsComp.id = b2CreateBody(m_worldID, &physicsComp.bodyDef);
		b2Polygon groundBox = b2MakeBox(renderComp.halfExtent.x, renderComp.halfExtent.y);
		b2ShapeDef groundShapeDef = b2DefaultShapeDef();
		b2CreatePolygonShape(physicsComp.id, &groundShapeDef, &groundBox);

		auto& transformComp = m_scene.emplace<TransformComponent>(m_platform);

		b2Vec2 bodyPos = b2Body_GetPosition(physicsComp.id);
		transformComp.translation = glm::vec2(bodyPos.x, bodyPos.y);
		transformComp.recalc();
	}

	m_cameraEntt = m_scene.create();
	auto& transformComp = m_scene.emplace<TransformComponent>(m_cameraEntt);
}

void FinalProject::handleInput() {

	auto& physicsComp = m_scene.get<PhysicsComponent>(m_player);
	auto& animationComp = m_scene.get<AnimationComponent>(m_player);

	animationComp.animState = animStates::Idle;
	glm::vec2 targetVel = { 0.f, 0.f };
	float speed = 3.f;

	bool keyPressed{ false };
	if (InputSystem::get().isKeyPressedPoll(GLFW_KEY_A)) {
		targetVel.x -= speed;
		animationComp.animState = animStates::Running;
		keyPressed = true;
	}
	if (InputSystem::get().isKeyPressedPoll(GLFW_KEY_D)) {
		targetVel.x += speed;
		animationComp.animState = animStates::Running;
		keyPressed = true;
	}
	if (InputSystem::get().isKeyPressed(GLFW_KEY_SPACE)) {
		b2Body_ApplyLinearImpulseToCenter(physicsComp.id, b2Vec2(0.f, 0.75f), true);
		animationComp.animState = animStates::Running;
	}
	InputSystem::get().m_keyStates.clear(); //!< Prevents stuck input register

	auto b2Vel = b2Body_GetLinearVelocity(physicsComp.id);
	targetVel.y = b2Vel.y;
	glm::vec2 dv = targetVel - glm::vec2(b2Vel.x, b2Vel.y);
	glm::vec2 a = dv / m_deltaTime;
	
	glm::vec2 force = a * b2Body_GetMass(physicsComp.id);
	b2Vec2 f(force.x, force.y);

	if(keyPressed) b2Body_ApplyForceToCenter(physicsComp.id, f, true);
}

void FinalProject::handleAnimation() {
	auto& animationComp = m_scene.get<AnimationComponent>(m_player);
	auto& renderComp = m_scene.get<RenderComponent>(m_player);

	while (animStates::Idle) {
		animationComp.playAnimation(m_scene, m_player, 12, 12);
	}

	TextureDescription playerRunningTexDesc = {
		.src = "./assets/textures/player-spriteSheets/Tuxedo-Run.png",
		.width = 192,
		.height = 16,
		.channels = 4
	};

	GLuint runningTex = m_renderer.loadTexture(playerRunningTexDesc);
	GLuint playerRunningTexHandle = m_renderer.getHandle(runningTex);

	while (animStates::Running) {
		renderComp.textureHandle = playerRunningTexHandle;
		animationComp.playAnimation(m_scene, m_player, 6, 6);
	}
}

void FinalProject::moveCamera() {
	auto& physicsComp = m_scene.get<PhysicsComponent>(m_player);
	auto& renderComp = m_scene.get<RenderComponent>(m_player);
	auto& cameraTransform = m_scene.get<TransformComponent>(m_cameraEntt);

	if (b2Body_GetPosition(physicsComp.id).x - renderComp.halfExtent.x > m_bounds) {
		cameraTransform.translation += glm::vec2(10.f, 0.f);
		cameraTransform.recalc();
		m_bounds += 10.f;
	}
	
	m_camera.updateView(cameraTransform.transform);
	GLuint viewLoc = glGetUniformLocation(m_renderer.getShaderID(), "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(m_camera.view)); //!< Set the view matrix uniform in the shader
}

void FinalProject::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}