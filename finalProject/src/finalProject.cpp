#include "finalProject.hpp"
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>

FinalProject::FinalProject() {

}

void FinalProject::onRender() {
	m_renderer.render(m_scene);
}

void FinalProject::onUpdate() {

	tick();
}

void FinalProject::generateLevel() {

}

void FinalProject::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}