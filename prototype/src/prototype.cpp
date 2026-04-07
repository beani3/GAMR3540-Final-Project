#include "prototype.hpp"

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