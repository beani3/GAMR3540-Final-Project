#include "prototype.hpp"
#include <sstream>
#include <fstream>
#include <glm/ext/matrix_clip_space.hpp>
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>

Prototype::Prototype() {

	generateLevel();

	/**
	 * TODO:
	 * - Set scene to current scene.
	 * - Clear screen with glClear and set clear color.
	 * - Set FBO.
	 * - Set camera view and projection matrices.
	 * - Set viewport.
	 * - Render scene.
	 */
}

Prototype::~Prototype() {
	
}

void Prototype::onRender() {
	m_renderer.onRender(m_scene);
}

void Prototype::onUpdate() {

}

void Prototype::generateLevel() {
	/** 
	 * TODO:
	 * - Move public drawQuadSSBO() function logic here and delete function from renderer class.
	 * - Create and attach RenderComponent and TransformComponent to the quad entity.
	 * - Create and attach TranformComponent to camera entity.
	 */
}