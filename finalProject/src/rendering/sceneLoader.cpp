#pragma once
#include "rendering/sceneLoader.hpp"
#include <sstream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <box2d/box2d.h>
#include "finalProject.hpp"

void SceneLoader::LoadFromFile(std::filesystem::path filepath) {

	std::ifstream stream(filepath);
	std::stringstream sstream;
	sstream << stream.rdbuf();

	nlohmann::json data = nlohmann::json::parse(sstream.str());

	for (auto& layer : data["layers"])
	{
		if (layer["type"] == "tilelayer")
		{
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
			// Create tilemap here:
			// data["tilesets"] is a list of tileset properties
			// data["tilesets"][i]["source"] is the tileset source
			// With one tileset just use data["tilesets"][0]
		}
		else if (layer["type"] == "objectgroup")
		{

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
					groundDef.position = { object["x"], object["y"] };
					b2BodyId groundID = b2CreateBody(FinalProject::get().getWorldID(), &groundDef);
					b2Polygon groundBox = b2MakeBox(object["width"], object["height"]);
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
	return tilesetJsonPath / ".." / data["image"];
}
