#include "prototype.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>

Prototype::Prototype() {
	generateLevel();
	onRender();
}

void Prototype::onRender() {
	m_renderer.onRender(m_scene);
}

void Prototype::onUpdate() {
	
	tick(); //!< Ensure this is at the bottom of the update loop to calculate delta time for the next frame
}

void Prototype::generateLevel() {
	
	glm::vec2 quadVertices[] = {
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)		//!< Top-right
	};

	glm::vec2 quadUV[] = {
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)		//!< Top-right
	};

	GLuint quadVao; //!< Create VAO
	glCreateVertexArrays(1, &quadVao);
	glBindVertexArray(quadVao);

	TextureDescription quadTexDesc = {
		.src = "./assets/textures/missing_texture.png",
		.width = 512,
		.height = 512,
		.channels = 4
	};

	GLuint quadTexture = 0;
	m_renderer.loadTexture(quadTexDesc); //!< Load texture and get OpenGL texture ID
	GLuint quadHandle = m_renderer.getHandle(quadTexture); //!< Get texture handle for bindless textures (not used in shader yet)

	m_quad = m_scene.create();

	{
		auto& renderComp = m_scene.emplace<RenderComponent>(m_quad);

		renderComp.vertices[0] = quadVertices[0];
		renderComp.vertices[1] = quadVertices[1];
		renderComp.vertices[2] = quadVertices[2];
		renderComp.vertices[3] = quadVertices[3];

		renderComp.uvs[0] = quadUV[0];
		renderComp.uvs[1] = quadUV[1];
		renderComp.uvs[2] = quadUV[2];
		renderComp.uvs[3] = quadUV[3];

		renderComp.textureHandle = quadHandle;
	}
}

void Prototype::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}