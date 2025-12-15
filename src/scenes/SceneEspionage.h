#pragma once

#include "Scene.h"
#include "Entity.h"
#include "Components.h"
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include <random>

class SceneEspionage : public Scene
{
protected:
		enum class ActionName
		{
				ENTER,
				RETURN,
				SUBMIT
		};

		enum class EspionageState
		{
				SHOWING_INTRO,
				ANAGRAM_CHALLENGE,    // Decode Imperial word (key)
				MISSING_LETTERS,       // Complete Native word (recovery)
				SUCCESS_SCREEN,
				FAILURE_SCREEN,
				COUNT
		};

		EspionageState m_state;

		// Challenge data
		std::shared_ptr<Entity> m_targetBuilding;
		std::string m_imperialWord;           // Original imperial word
		std::string m_scrambledImperial;      // Scrambled version (anagram)
		std::string m_nativeWord;             // Native translation
		std::string m_hiddenNative;           // Native word with missing letters
		std::vector<int> m_missingIndices;    // Positions of missing letters

		// User input
		std::string m_anagramAnswer;
		std::string m_nativeAnswer;

		// Results
		bool m_anagramCorrect;
		bool m_nativeCorrect;

		// UI elements
		sf::Font m_font;
		sf::Text m_titleText;
		sf::Text m_challengeText;
		sf::Text m_inputLabel;
		sf::Text m_userInput;
		sf::Text m_hintText;
		sf::Text m_resultText;
		sf::RectangleShape m_dialogueBox;
		sf::RectangleShape m_inputBox;

		void init();
		void generateChallenges();
		std::string scrambleWord(const std::string& word);
		std::string createMissingLetters(const std::string& word, std::vector<int>& missingIndices);
		std::string getBuildingName() const;

		void checkAnagramAnswer();
		void checkNativeAnswer();
		void captureBuilding();

		// State update functions
		void updateShowingIntro(std::string& help);
		void updateAnagramChallenge(std::string& help);
		void updateMissingLetters(std::string& help);
		void updateSuccessScreen(std::string& help);
		void updateFailureScreen(std::string& help);

		// State action handlers
		void handleShowingIntro(const Action& action, ActionName act);
		void handleAnagramChallenge(const Action& action, ActionName act);
		void handleMissingLetters(const Action& action, ActionName act);
		void handleSuccessScreen(const Action& action, ActionName act);
		void handleFailureScreen(const Action& action, ActionName act);

		using updateStateFunc = void(SceneEspionage::*)(std::string& help);
		static constexpr std::array<updateStateFunc, (size_t)EspionageState::COUNT> m_updateTable = {
				&SceneEspionage::updateShowingIntro,
				&SceneEspionage::updateAnagramChallenge,
				&SceneEspionage::updateMissingLetters,
				&SceneEspionage::updateSuccessScreen,
				&SceneEspionage::updateFailureScreen
		};

		using actionStateFunc = void(SceneEspionage::*)(const Action& action, ActionName act);
		static constexpr std::array<actionStateFunc, (size_t)EspionageState::COUNT> m_actionTable = {
				&SceneEspionage::handleShowingIntro,
				&SceneEspionage::handleAnagramChallenge,
				&SceneEspionage::handleMissingLetters,
				&SceneEspionage::handleSuccessScreen,
				&SceneEspionage::handleFailureScreen
		};

		void onEnd() override;
		void update() override;
		void sDoAction(const Action& action) override;

public:
		SceneEspionage(GameEngine* gameEngine, std::shared_ptr<Entity> building);
		void sRender() override;
};
