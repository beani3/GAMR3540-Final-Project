#pragma once

#include <filesystem>
#include "rendering/renderer.hpp"

class SceneLoader
{
public:
	SceneLoader(Scene* scene) : m_Scene(scene) {}
	void LoadFromFile(std::filesystem::path filepath);
private:
	std::filesystem::path GetTilesetPath(std::filesystem::path tilesetJsonPath);
	Scene* m_Scene;
};