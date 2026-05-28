#pragma once
#include <sstream>
#include <fstream>
#include "rendering/sceneLoader.hpp"
#include "finalProject.hpp"
#include <nlohmann/json.hpp>
#include <components/renderComponent.hpp>
#include <components/transformComponent.hpp>
#include <components/physicsComponent.hpp>
#include <components/tilemapComponent.hpp>
#include <entt/entt.hpp>
#include <iostream>

void SceneLoader::LoadScene(Scene& scene, std::filesystem::path filepath, b2WorldId worldID) {

	std::ifstream stream(filepath);
	std::stringstream sstream;
	sstream << stream.rdbuf();

	nlohmann::json data = nlohmann::json::parse(sstream.str());

	for (auto& layer : data["layers"])
	{
		if (layer["type"] == "tilelayer")
		{
			entt::entity tilemap = scene.create();
			auto& tilemapComp = scene.emplace<TilemapComponent>(tilemap);
			auto& renderComp = scene.emplace<RenderComponent>(tilemap);

			std::filesystem::path tilesetPath = GetTilesetPath("./assets/textures/kennyAsset/renderer-platformer-tilemap.json");
			std::string tempStr = tilesetPath.string();
			TextureDescription tilemapTexDesc = {
				.src = tempStr.c_str(),
			};

			GLuint tilemapTexture = m_renderer.loadTexture(tilemapTexDesc);
			int tilesetWidth = tilemapTexDesc.getWidth() / data["tilewidth"];
			uint64_t tilemapHandle = m_renderer.getHandle(tilemapTexture);
			renderComp.textureHandle = tilemapHandle;

			int id = 0;
			int sortingIndex = 0;
			for (auto& property : layer["properties"])
			{
				if (property["name"] == "id")
				{
					id = property["value"];
				}
				else if (property["name"] == "sortingIndex")
				{
					sortingIndex = property["value"];
				}
			}

			std::vector<int> tiles = layer["data"];
			tilemapComp.vertices.resize(layer["width"].get<int>() * layer["height"].get<int>() * 4);

			glm::vec2 tileSize = { data["tilewidth"].get<int>(), data["tileheight"].get<int>() };

			for (unsigned int i = 0; i < layer["width"]; ++i)
			{
				for (unsigned int j = 0; j < layer["height"]; ++j)
				{
					int var = i + j * layer["width"];
					int tileNumber = tiles[i + j * layer["width"]] - 1;

					if (tileNumber < 0) continue;

					int tileU = tileNumber % tilesetWidth;
					int tileV = tileNumber / tilesetWidth;
						
					int idx = (i + j * layer["width"].get<int>()) * 4;

					tilemapComp.vertices[idx + 0].position = glm::vec2(i * tileSize.x, j * tileSize.y);
					tilemapComp.vertices[idx + 1].position = glm::vec2((i + 1) * tileSize.x, j * tileSize.y);
					tilemapComp.vertices[idx + 2].position = glm::vec2(i * tileSize.x, (j + 1) * tileSize.y);
					tilemapComp.vertices[idx + 3].position = glm::vec2((i + 1) * tileSize.x, (j + 1) * tileSize.y);

					tilemapComp.vertices[idx + 0].uv = glm::vec2(tileU * tileSize.x, tileV * tileSize.y);
					tilemapComp.vertices[idx + 1].uv = glm::vec2((tileU + 1) * tileSize.x, tileV * tileSize.y);
					tilemapComp.vertices[idx + 2].uv = glm::vec2(tileU * tileSize.x, (tileV + 1) * tileSize.y);
					tilemapComp.vertices[idx + 3].uv = glm::vec2((tileU + 1) * tileSize.x, (tileV + 1) * tileSize.y);

					tilemapComp.vertices[idx + 0].colour = glm::vec4(1.f);
					tilemapComp.vertices[idx + 1].colour = glm::vec4(1.f);
					tilemapComp.vertices[idx + 2].colour = glm::vec4(1.f);
					tilemapComp.vertices[idx + 3].colour = glm::vec4(1.f);
				}
			}
		}
		else if (layer["type"] == "objectgroup")
		{
			float sf = 1.f / 100.f;
			// Parse custom types/objects:
			//
			for (auto& object : layer["objects"])
			{
				if (object["type"] == "Collider")
				{
					int id = 0;
					for (auto& property : layer["properties"])
					{
						if (property["name"] == "id")
						{
							id = property["value"];
						}
					}

					b2BodyDef groundDef = b2DefaultBodyDef();
					groundDef.position = { object["x"].get<float>() * sf, object["y"].get<float>() * sf };
					b2BodyId groundID = b2CreateBody(worldID, &groundDef);
					b2Polygon groundBox = b2MakeBox(object["width"].get<int>() * sf, object["height"].get<int>() * sf);
					b2ShapeDef groundShapeDef = b2DefaultShapeDef();
					b2CreatePolygonShape(groundID, &groundShapeDef, &groundBox);
				}
			}
		}
	}
}

std::filesystem::path SceneLoader::GetTilesetPath(std::filesystem::path tilesetJsonPath)
{
	std::ifstream stream(tilesetJsonPath);
	std::stringstream sstream;
	sstream << stream.rdbuf();

	nlohmann::json data = nlohmann::json::parse(sstream.str());
	return tilesetJsonPath.parent_path() / data["image"];
}
