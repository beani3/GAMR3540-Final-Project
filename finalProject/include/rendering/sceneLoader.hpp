#pragma once

#include <filesystem>
#include "rendering/renderer.hpp"
#include <box2d/box2d.h>

class SceneLoader
{
public:
	SceneLoader() = default;
	void LoadScene(Scene& scene, std::filesystem::path filepath, b2WorldId worldID);
private:
	Renderer m_renderer;
	std::filesystem::path GetTilesetPath(std::filesystem::path tilesetJsonPath);

};