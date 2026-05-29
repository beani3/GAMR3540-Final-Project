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
			std::filesystem::path tilesetPath = GetTilesetPath("./assets/textures/kennyAsset/renderer-platformer-tilemap.json");
			std::string tempStr = tilesetPath.string();
			TextureDescription tilemapTexDesc = {
				.src = tempStr.c_str(),
			};
			
			GLuint tilemapTexture = m_renderer.loadTexture(tilemapTexDesc);
			int tilesetWidth = (tilemapTexDesc.getWidth() / data["tilewidth"].get<int>());
			uint64_t tilemapHandle = m_renderer.getHandle(tilemapTexture);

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

			float sf = 1.f / 100.f;
			glm::vec2 tileSize = { data["tilewidth"].get<int>() * sf, data["tileheight"].get<int>() * sf };

			//for (unsigned int i = 6; i < 7; i++)
			for (unsigned int i = 0; i < layer["width"]; ++i)
			{
				//for (unsigned int j = 0; j < 1; ++j)
				for (unsigned int j = 0; j < layer["height"]; ++j)
				{
					int tileNumber = (tiles[i + j * layer["width"]]);
					if (tileNumber < 0) continue;

					float texWidth = (float)tilemapTexDesc.getWidth();
					float texHeight = (float)tilemapTexDesc.getHeight();

					int tileWidth = data["tilewidth"];
					int tileHeight = data["tileheight"];

					int tileX = tileNumber % tilesetWidth;
					int tileY = tileNumber / tilesetWidth;

					float u0 = (tileX * tileWidth) / texWidth;
					float u1 = ((tileX + 1) * tileWidth) / texWidth;

					float v0 = 1.0f - ((tileY + 1) * tileHeight) / texHeight;
					float v1 = 1.0f - (tileY * tileHeight) / texHeight;

					entt::entity tile = scene.create();
					auto& renderComp = scene.emplace<RenderComponent>(tile);

					renderComp.halfExtent = tileSize * 0.5f;
					renderComp.pos = { i * tileSize.x, ((layer["height"].get<int>() - 1 - j) * tileSize.y) };
					
					renderComp.u = { u0, v0 };
					renderComp.v = { u1, v1 };

					std::cout << "u: " << renderComp.u.x << " , " << renderComp.u.y << std::endl;
					std::cout << "v: " << renderComp.v.x << " , " << renderComp.v.y << std::endl;

					// tilemapComp.vertices[idx + 0].uv = glm::vec2(tileU * tileSize.x, tileV * tileSize.y);
					// tilemapComp.vertices[idx + 1].uv = glm::vec2((tileU + 1) * tileSize.x, tileV * tileSize.y);
					// tilemapComp.vertices[idx + 2].uv = glm::vec2(tileU * tileSize.x, (tileV + 1) * tileSize.y);
					// tilemapComp.vertices[idx + 3].uv = glm::vec2((tileU + 1) * tileSize.x, (tileV + 1) * tileSize.y);

					renderComp.colour = glm::vec4(1.f);
					renderComp.textureHandle = tilemapHandle;

					auto& transformComp = scene.emplace<TransformComponent>(tile);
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
