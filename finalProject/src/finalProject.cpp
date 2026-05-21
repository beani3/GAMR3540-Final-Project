#include "finalProject.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <core/input.hpp>
#include <iostream>

FinalProject::FinalProject() {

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
	handleInput();
	tick(); //!< Ensure this is at the bottom of the update loop to calculate delta time for the next frame
}

void FinalProject::generateLevel() {

	
}

void FinalProject::handleInput() {

	auto& transformComp = m_scene.get<TransformComponent>(m_player);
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
	cameraTransform.recalc(transformComp.transform);

	m_camera.updateView(cameraTransform.transform); //!< Update camera view matrix based on the camera entity's transform
	GLuint viewLoc = glGetUniformLocation(m_renderer.getShaderID(), "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(m_camera.view)); //!< Update the view matrix uniform in the shader
}

void FinalProject::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}