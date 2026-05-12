#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

/**
* @struct TransformComponent
* @brief A 2D transform component
*/
struct TransformComponent {

    glm::mat3 transform{ 1.f };          //!< Overall transform

    glm::vec2 translation{ 0.f, 0.f };  //!< Position
    float rotation = 0.f;               //!< Rotation in radians
    glm::vec2 scale{ 1.f, 1.f };        //!< Scale

    TransformComponent() = default;

    /** Constructor with values */
    TransformComponent(const glm::vec2& t, float r, const glm::vec2& s) :
        translation(t),
        rotation(r),
        scale(s)
    {
        recalc();
    }

    /** Recalculate local transform */
    void recalc()
    {
        float c = cos(rotation);
        float s = sin(rotation);

        transform = glm::mat3(1.f);

        // Rotation + Scale
        transform[0][0] = c * scale.x;
        transform[0][1] = s * scale.x;

        transform[1][0] = -s * scale.y;
        transform[1][1] = c * scale.y;

        // Translation
        transform[2][0] = translation.x;
        transform[2][1] = translation.y;
    }

    /** Recalculate relative to parent transform */
    void recalc(const glm::mat3& parent)
    {
        recalc();
        transform = parent * transform;
    }
};