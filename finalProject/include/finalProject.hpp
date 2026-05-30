#pragma once
#include <glm/glm.hpp>
#include <rendering/Renderer.hpp>
#include <rendering/camera.hpp>
#include "rendering/sceneLoader.hpp"
#include <box2d/box2d.h>

struct Platform {
	glm::vec4 colour{ glm::vec4(0.f) };
	glm::vec2 pos{ glm::vec4(0.f) };
	glm::vec2 halfExtent{ glm::vec4(0.f) };
	glm::vec2 u{ glm::vec2(0.f, 1.f) };
	glm::vec2 v{ glm::vec2(0.f, 1.f) };
	uint64_t texHandle{ 0 };
};

class FinalProject {
public:
	FinalProject();
	~FinalProject() = default;
	void onRender();
	void onUpdate();
private:
	void generateLevel();
	void handleInput();
	void handleAnimationState();
	void handleAnimation();
	void updateAnimation(float dt);
	void moveCamera();
	void tick();
private:
	Renderer m_renderer; //!< The renderer responsible for drawing the scene
	Scene m_scene;
	Camera m_camera; //!< Camera instance providing view and projection matrices for rendering
	SceneLoader m_sceneLoader;

	b2WorldDef m_worldDef;

	std::vector<Platform> m_platforms;

	/** Default values for colour and handle */
	glm::vec4 m_defaultColour{ glm::vec4(1.0) };
	uint64_t m_defaultTextureHandle{ 0 };
	uint64_t m_runTexHandle{ 0 };
	uint64_t m_idleTexHandle{ 0 };

	/** Scene entities used in the prototype. */
	entt::entity m_cameraEntt{ entt::null }; //!< Camera entity 
	entt::entity m_player{ entt::null }; //!< First quad entity
	entt::entity m_platform{ entt::null }; //!< First quad entity

	b2WorldId m_worldID;

	/** Frame timing state. */
	float m_deltaTime{ 0.00001f };
	float m_currentFrame{ 0.f };
	float m_lastFrame{ 0.f };

	/** Physics simulation variables */
	float m_bounds{ 5.f };
	int m_subStep{ 0 };

	GLuint m_defaultTexture{ 0 }; //!< Default texture 
};