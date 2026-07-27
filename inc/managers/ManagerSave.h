#pragma once

#include <string>
#include <ftsream>
#include <memory>
#include "ManagerWorld.h"
#include "ManagerEntity.h"
#include "ManagerMap.h"
#include "Components.h"

class SaveManager
{
public:
		static const std::string SAVE_FILE_PATH;

		static bool saveGame(const WorldManager& worldMgr, const EntityManager& entityMgr, const MapManager& mapMgr, const std::string& playerName);
		static bool loadGame(WorldManager& worldMgr, EntityManager& entityMgr, MapManager& mapMgr, std::string& playerName);

		static bool saveFileExists();
		static void deleteSave();

private:
		static void saveWorldState(std::ofstream& file, const WorldManager& worldMgr);
		static void savePlayerData(std::ofstream& file, const std::string& playerName);
		static void saveMapData(std::ofstream& file, const MapManager& mapMgr);
		static void savePopulationEntities(std::ofstream& file, const EntityManager& entityMgr);

		static bool loadWorldState(std::ifstream& file, WorldManager& worldMgr);
		static bool loadPlayerData(std::ifstream& file, std::string& playerName);
		static bool loadMapData(std::ifstream& file, MapManager& mapMgr);
		static bool loadPopulationEntities(std::ifstream& file, EntityManager& entityMgr);

		static std::shared_ptr<Entity> findPathAtPosition(EntityManager& entityMgr, const sf::Vector2f& pos);
};
