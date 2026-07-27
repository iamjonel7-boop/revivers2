#include "ManagerSave.h"
#include <iostream>
#include <sstream>

const std::string SaveManager::SAVE_FILE_PATH = "../file/savegame.txt";

bool SaveManager::saveGame(const WorldManager& worldMgr,
                           const EntityManager& entityMgr,
                           const std::string& playerName)
{
		std::ofstream saveFile(SAVE_FILE_PATH, std::ios::out | std::ios::trunc);

		if (!saveFile.is_open())
		{
				std::cerr << "Failed to create save file!" << std::endl;
				return false;
		}

		std::cout << "Saving game..." << std::endl;

		// Save format version (for future compatibility)
		saveFile << "VERSION 1" << std::endl;

		// Save world state
		saveWorldState(saveFile, worldMgr);

		// Save player data
		savePlayerData(saveFile, playerName);

		// Save population entities
		savePopulationEntities(saveFile, entityMgr);

		saveFile.close();
		std::cout << "Game saved successfully!" << std::endl;
		return true;
}

void SaveManager::saveWorldState(std::ofstream& file, const WorldManager& worldMgr)
{
		file << "[WORLD_STATE]" << std::endl;
		file << "currentYear " << WorldManager::currentYear << std::endl;
		file << "population " << WorldManager::population << std::endl;
		file << "nativeEthnicity " << WorldManager::nativEthnicity << std::endl;
		file << "imperialEthnicity " << WorldManager::imperialEthnicity << std::endl;
		file << "nativeSpeakers " << WorldManager::nativeSpeakers << std::endl;
		file << "imperialSpeakers " << WorldManager::imperialSpeakers << std::endl;
		file << "timeScale " << WorldManager::timeScale << std::endl;
		file << "monthsPassed " << WorldManager::monthsPassed << std::endl;
		file << "birthRate " << WorldManager::birthRate << std::endl;
		file << "deathRate " << WorldManager::deathRate << std::endl;
}

void SaveManager::savePlayerData(std::ofstream& file, const std::string& playerName)
{
		file << "[PLAYER_DATA]" << std::endl;
		file << "playerName " << playerName << std::endl;
}

void SaveManager::savePopulationEntities(std::ofstream& file, const EntityManager& entityMgr)
{
		file << "[POPULATION_ENTITIES]" << std::endl;

		auto& natEntities = const_cast<EntityManager&>(entityMgr).getEntities("nat_ethnic");
		auto& impEntities = const_cast<EntityManager&>(entityMgr).getEntities("imp_ethnic");

		file << "nativeCount " << natEntities.size() << std::endl;
		file << "imperialCount " << impEntities.size() << std::endl;

		// Save native entities
		for (const auto& entity : natEntities)
		{
				if (entity->hasComponent<CPopulation>())
				{
						auto& pop = entity->getComponent<CPopulation>();
						file << "native "
							 << static_cast<int>(pop.ethnicity) << " "
							 << static_cast<int>(pop.speakingLanguage) << " "
							 << pop.age << " "
							 << pop.maxAge << std::endl;
				}
		}

		// Save imperial entities
		for (const auto& entity : impEntities)
		{
				if (entity->hasComponent<CPopulation>())
				{
						auto& pop = entity->getComponent<CPopulation>();
						file << "imperial "
							 << static_cast<int>(pop.ethnicity) << " "
							 << static_cast<int>(pop.speakingLanguage) << " "
							 << pop.age << " "
							 << pop.maxAge << std::endl;
				}
		}
}

bool SaveManager::loadGame(WorldManager& worldMgr,
                           EntityManager& entityMgr,
                           std::string& playerName)
{
		std::ifstream loadFile(SAVE_FILE_PATH, std::ios::in);

		if (!loadFile.is_open())
		{
				std::cerr << "No save file found!" << std::endl;
				return false;
		}

		std::cout << "Loading game..." << std::endl;

		std::string line;

		// Read version
		if (!std::getline(loadFile, line))
		{
				std::cerr << "Invalid save file format!" << std::endl;
				return false;
		}

		// Load world state
		if (!loadWorldState(loadFile, worldMgr))
		{
				std::cerr << "Failed to load world state!" << std::endl;
				return false;
		}

		// Load player data
		if (!loadPlayerData(loadFile, playerName))
		{
				std::cerr << "Failed to load player data!" << std::endl;
				return false;
		}

		// Load population entities
		if (!loadPopulationEntities(loadFile, entityMgr))
		{
				std::cerr << "Failed to load population entities!" << std::endl;
				return false;
		}

		loadFile.close();
		std::cout << "Game loaded successfully!" << std::endl;
		return true;
}

bool SaveManager::loadWorldState(std::ifstream& file, WorldManager& worldMgr)
{
		std::string line;

		// Find [WORLD_STATE] section
		while (std::getline(file, line))
		{
				if (line == "[WORLD_STATE]")
						break;
		}

		if (file.eof())
				return false;

		// Read world state values
		std::string key;
		while (std::getline(file, line))
		{
				if (line.empty() || line[0] == '[')
				{
						// Rewind one line for next section
						file.seekg(-static_cast<int>(line.length()) - 1, std::ios::cur);
						break;
				}

				std::istringstream iss(line);
				if (!(iss >> key))
						continue;

				if (key == "currentYear")
						iss >> WorldManager::currentYear;
				else if (key == "population")
						iss >> WorldManager::population;
				else if (key == "nativeEthnicity")
						iss >> WorldManager::nativEthnicity;
				else if (key == "imperialEthnicity")
						iss >> WorldManager::imperialEthnicity;
				else if (key == "nativeSpeakers")
						iss >> WorldManager::nativeSpeakers;
				else if (key == "imperialSpeakers")
						iss >> WorldManager::imperialSpeakers;
				else if (key == "timeScale")
						iss >> WorldManager::timeScale;
				else if (key == "monthsPassed")
						iss >> WorldManager::monthsPassed;
				else if (key == "birthRate")
						iss >> WorldManager::birthRate;
				else if (key == "deathRate")
						iss >> WorldManager::deathRate;
		}

		return true;
}

bool SaveManager::loadPlayerData(std::ifstream& file, std::string& playerName)
{
		std::string line;

		// Find [PLAYER_DATA] section
		while (std::getline(file, line))
		{
				if (line == "[PLAYER_DATA]")
						break;
		}

		if (file.eof())
				return false;

		// Read player name
		std::string key;
		while (std::getline(file, line))
		{
				if (line.empty() || line[0] == '[')
				{
						file.seekg(-static_cast<int>(line.length()) - 1, std::ios::cur);
						break;
				}

				std::istringstream iss(line);
				if (!(iss >> key))
						continue;

				if (key == "playerName")
				{
						std::getline(iss >> std::ws, playerName);
				}
		}

		return true;
}

bool SaveManager::loadPopulationEntities(std::ifstream& file, EntityManager& entityMgr)
{
		std::string line;

		// Find [POPULATION_ENTITIES] section
		while (std::getline(file, line))
		{
				if (line == "[POPULATION_ENTITIES]")
						break;
		}

		if (file.eof())
				return false;

		int nativeCount = 0;
		int imperialCount = 0;

		// Read counts
		std::string key;
		std::getline(file, line);
		std::istringstream(line) >> key >> nativeCount;

		std::getline(file, line);
		std::istringstream(line) >> key >> imperialCount;

		// Load entities (simplified - actual implementation needs path assignment)
		for (int i = 0; i < nativeCount; i++)
		{
				if (!std::getline(file, line))
						break;

				std::istringstream iss(line);
				std::string type;
				int eth, lang, age, maxAge;

				iss >> type >> eth >> lang >> age >> maxAge;

				auto entity = entityMgr.addEntity("nat_ethnic");
				auto& pop = entity->addComponent<CPopulation>(
						static_cast<Ethnicity>(eth),
						static_cast<Language>(lang)
						);
				pop.age = age;
				pop.maxAge = maxAge;
		}

		for (int i = 0; i < imperialCount; i++)
		{
				if (!std::getline(file, line))
						break;

				std::istringstream iss(line);
				std::string type;
				int eth, lang, age, maxAge;

				iss >> type >> eth >> lang >> age >> maxAge;

				auto entity = entityMgr.addEntity("imp_ethnic");
				auto& pop = entity->addComponent<CPopulation>(
						static_cast<Ethnicity>(eth),
						static_cast<Language>(lang)
						);
				pop.age = age;
				pop.maxAge = maxAge;
		}

		return true;
}

bool SaveManager::saveFileExists()
{
		std::ifstream file(SAVE_FILE_PATH);
		return file.good();
}

void SaveManager::deleteSave()
{
		std::remove(SAVE_FILE_PATH.c_str());
		std::cout << "Save file deleted." << std::endl;
}

bool SaveManager::loadMapData(std::ifstream& file, MapManager& mapMgr, EntityManager& entityMgr)
{
		std::string line;

		// Find [MAP_DATA] section
		while (std::getline(file, line))
		{
				if (line == "[MAP_DATA]")
						break;
		}

		if (file.eof())
				return false;

		int mapWidth = 0, mapHeight = 0;
		int buildingCount = 0, pathCount = 0;

		std::string key;

		// Read map dimensions
		std::getline(file, line);
		std::istringstream(line) >> key >> mapWidth;

		std::getline(file, line);
		std::istringstream(line) >> key >> mapHeight;

		// Read building count
		std::getline(file, line);
		std::istringstream(line) >> key >> buildingCount;

		// Vectors to collect coordinates
		std::vector<sf::Vector2u> buildingCoords;

		// Load buildings
		for (int i = 0; i < buildingCount; i++)
		{
				if (!std::getline(file, line))
						break;

				std::istringstream iss(line);
				std::string type;
				unsigned int x, y;
				int buildingType;
				std::string nativeName, imperialName;
				bool isClaimed;

				iss >> type >> x >> y >> buildingType >> nativeName >> imperialName >> isClaimed;

				// Store coordinate
				buildingCoords.push_back(sf::Vector2u(x, y));

				// Create building entity
				auto building = entityMgr.addEntity("building");
				building->addComponent<CTransform>();
				auto& transform = building->getComponent<CTransform>();
				transform.position.x = static_cast<float>(x);
				transform.position.y = static_cast<float>(y);

				auto shape = std::make_shared<sf::RectangleShape>(sf::Vector2f(20.f, 20.f));
				shape->setFillColor(sf::Color::Red);
				building->addComponent<CShape>(shape);

				building->addComponent<CBuilding>();
				auto& bComp = building->getComponent<CBuilding>();
				bComp.type = static_cast<Building>(buildingType);
				bComp.nativeName = (nativeName == "none") ? "" : nativeName;
				bComp.imperialName = (imperialName == "none") ? "" : imperialName;
				bComp.isClaimed = isClaimed;
		}

		// Read path count
		std::getline(file, line);
		std::istringstream(line) >> key >> pathCount;

		// Vector to collect path coordinates
		std::vector<sf::Vector2u> pathCoords;

		// Load paths
		for (int i = 0; i < pathCount; i++)
		{
				if (!std::getline(file, line))
						break;

				std::istringstream iss(line);
				std::string type;
				unsigned int x, y;

				iss >> type >> x >> y;

				// Store coordinate
				pathCoords.push_back(sf::Vector2u(x, y));

				// Create path entity
				auto path = entityMgr.addEntity("path");
				path->addComponent<CTransform>();
				auto& transform = path->getComponent<CTransform>();
				transform.position.x = static_cast<float>(x);
				transform.position.y = static_cast<float>(y);

				auto shape = std::make_shared<sf::RectangleShape>(sf::Vector2f(20.f, 20.f));
				shape->setFillColor(sf::Color::Green);
				path->addComponent<CShape>(shape);

				path->addComponent<CPath>();
		}

		// Store the coordinates in MapManager for future reference
		mapMgr.loadMapFromCoordinates(buildingCoords, pathCoords);

		return true;
}
