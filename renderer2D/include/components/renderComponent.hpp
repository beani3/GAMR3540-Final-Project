#pragma once
#include <glm/glm.hpp>

/**
 * @file renderComponent.hpp
 * @brief Component describing renderable quad data for an entity.
 *
 * This component stores per-entity vertex, UV and colour data that the
 * renderer will read when building draw batches. Texture usage is via
 * a bindless texture handle.
 */

struct RenderComponent {
	/**
	 * @brief Vertex colour used when rendering.
	 *
	 * RGBA colour applied to the quad's vertices. Default is white (1.0).
	 */
	glm::vec4 colour{ glm::vec4(1.f) };

	/**
	 * @brief Positions of the 4 quad vertices in local/simple 2D coordinates.
	 *
	 * The renderer expects quads with exactly four vertices. Order is:
	 * [0] bottom-left, [1] bottom-right, [2] top-left, [3] top-right.
	 */
	glm::vec2 pos;
	glm::vec2 halfExtent;

	/**
	 * @brief Texture coordinates associated with each vertex.
	 *
	 * UVs map the provided texture to the quad. Matches `vertices` ordering.
	 */
	glm::vec2 uvs[4];

	/**
	 * @brief Bindless texture handle for the texture used by this quad.
	 *
	 * A value of 0 indicates "no texture". The handle is produced by the
	 * renderer via `Renderer::getHandle`.
	 */
	uint64_t textureHandle{ 0 };
};