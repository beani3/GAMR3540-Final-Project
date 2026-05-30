#pragma once
#include "glm/glm.hpp"
#include "rendering/renderer.hpp"
#include "components/renderComponent.hpp"
#include "entt/entt.hpp"

enum animStates { Idle, Running, Jumping };

struct AnimationComponent {
	int frames{ 0 };
	int currentFrame{ 0 };
	int remainingFrames{ 0 };
	animStates animState{ Idle };

	void playAnimation(Scene& scene, entt::entity entity, int frames, int remainingFrames) {
		auto& renderComp = scene.get<RenderComponent>(entity);

		for (int i = 0; i < frames; i++) {
			renderComp.u = { 0, 1 / remainingFrames };
			remainingFrames--;

			if (remainingFrames < 1) {
				remainingFrames = frames;
			}
		}
	}
};