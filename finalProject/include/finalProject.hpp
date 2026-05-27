#pragma once
#include <glm/glm.hpp>
#include <rendering/Renderer.hpp>
#include <rendering/camera.hpp>
#include <box2d/box2d.h>

class FinalProject {
public:
	FinalProject();
	~FinalProject() = default;
	void onRender();
	void onUpdate();

	inline static FinalProject& get() {
		static FinalProject s_instance;
		return s_instance;
	}

	b2WorldId getWorldID() { return m_worldID; }
private:
	void generateLevel();
	void handleInput();
	void moveCamera();
	void tick();
private:
	Renderer m_renderer; //!< The renderer responsible for drawing the scene
	Scene m_scene;
	Camera m_camera; //!< Camera instance providing view and projection matrices for rendering

	b2WorldDef m_worldDef;

	/** Default values for colour and handle */
	glm::vec4 m_defaultColour{ glm::vec4(1.0) };
	uint64_t m_defaultTextureHandle{ 0 };

	/** Scene entities used in the prototype. */
	entt::entity m_cameraEntt{ entt::null }; //!< Camera entity 
	entt::entity m_player{ entt::null }; //!< First quad entity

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