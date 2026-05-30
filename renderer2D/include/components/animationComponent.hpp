#pragma once
#include "glm/glm.hpp"
#include "rendering/renderer.hpp"
#include "components/renderComponent.hpp"
#include "entt/entt.hpp"

enum animStates { Idle, Running, Jumping };

struct AnimationComponent
{
    animStates animState{ animStates::Idle };
    animStates previousState{ animStates::Idle };

    int frames{ 1 };
    int currentFrame{ 0 };

    float frameTime{ 0.1f };
    float timer{ 0.0f };
};