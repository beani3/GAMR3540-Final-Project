#pragma once
#include "glm/glm.hpp"
#include "rendering/renderer.hpp"

class FinalProject {
public:

	FinalProject();
	~FinalProject() = default;
	void onRender();
private:
	void onUpdate();
	void generateLevel();
	void tick();
private:
	Renderer m_renderer;
	Scene m_scene;
	glm::vec4 m_defaultColour{ glm::vec4(1.0) };
	uint64_t m_defaultTextureHandle{ 0 };
	entt::entity m_camera{ entt::null };
	entt::entity m_player{ entt::null };
	float m_deltaTime{ 0.f };
	float m_currentFrame{ 0.f };
	float m_lastFrame{ 0.f };
	GLuint m_defaultTexture{ 0 };
};