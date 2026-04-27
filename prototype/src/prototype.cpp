#include "prototype.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>

Prototype::Prototype() {
	generateLevel();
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
	m_renderer.loadTexture(quadTexture, quadTexDesc); //!< Load texture and get OpenGL texture ID
	GLuint quadHandle = m_renderer.getHandle(quadTexture); //!< Get texture handle for bindless textures (not used in shader yet)

	GLuint quadVert = 0;
	m_renderer.CompileShader(quadVert, "./assets/shaders/quadPVPVert.glsl", GL_VERTEX_SHADER);
	GLuint quadFrag = 0;
	m_renderer.CompileShader(quadFrag, "./assets/shaders/quadPVPFrag.glsl", GL_FRAGMENT_SHADER);

	GLuint quadShader = 0;
	quadShader = glCreateProgram();
	glAttachShader(quadShader, quadVert);
	glAttachShader(quadShader, quadFrag);
	glLinkProgram(quadShader);

	/** Binding camera uniform */
	glm::mat4 view = glm::mat4(1.f); //!< Simple view matrix that translates the scene backwards along the z-axis)
	GLuint viewLoc = glGetUniformLocation(quadShader, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]); //!< Set the view matrix uniform in the shader

	glm::mat4 projection = glm::ortho(0, 1024, 800, 0); //!< Simple orthographic projection matrix that maps the scene to the window dimensions
	GLuint projLoc = glGetUniformLocation(quadShader, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]); //!< Set the projection matrix uniform in the shader

	m_quad = m_scene.m_entities.create();

	{
		auto& renderComp = m_scene.m_entities.emplace<RenderComponent>(m_quad);

		renderComp.vertices[0] = quadVertices[0];
		renderComp.vertices[1] = quadVertices[1];
		renderComp.vertices[2] = quadVertices[2];
		renderComp.vertices[3] = quadVertices[3];

		renderComp.uvs[0] = quadUV[0];
		renderComp.uvs[1] = quadUV[1];
		renderComp.uvs[2] = quadUV[2];
		renderComp.uvs[3] = quadUV[3];

		renderComp.textureHandle = quadHandle;
		renderComp.shaderProgram = quadShader;
	}
}

void Prototype::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}