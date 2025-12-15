#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <map>
#include "ManagerWorld.h"
#include "ManagerGrammar.h"

class Scene;
class WorldManager;

typedef std::map<std::string, std::shared_ptr<Scene>> SceneMap;

class GameEngine
{
		sf::Clock m_clock;
		float m_deltaTime;

		sf::RenderWindow m_window;

		std::string m_currentScene;
		SceneMap m_sceneMap;

		bool m_running = true;

		void init();
		void update();
		void sUserInput();

		std::shared_ptr<Scene> currentScene();
		std::unique_ptr<WorldManager> m_world;
		std::unique_ptr<GrammarManager> m_grammar;

public:
		GameEngine();

		WorldManager* getWorldManager();
		const WorldManager* getWorldManager() const;

		GrammarManager* getGrammarManager();
		const GrammarManager* getGrammarManager() const;

		void changeScene(const std::string& sceneName,
						 std::shared_ptr<Scene> scene,
						 bool endCurrentScene = false);

		std::shared_ptr<Scene> getCurrentScene();

		std::shared_ptr<const Scene> getCurrentScene() const;

		void quit();
		void run();
		void sRender();

		float getDeltaTime() const;

		sf::RenderWindow& window();
		bool isRunning();

		size_t windowWidth() const;
		size_t windowHeight() const;

};
