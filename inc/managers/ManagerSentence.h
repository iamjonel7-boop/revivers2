#pragma once

#include "GrammarBicol.h"
#include "Scene.h"
#include "Components.h"
#include "Entity.h"
#include <string>
#include "GameEngine.h"

class BicolGrammar;

enum class SentencingState
{
		IDLE,
		SELECTING_ENTITY,
		SELECTING_PRONOUN,
		MARKING_ENTITY,
		SELECTING_VERB,
		CONJUGATING_VERB,
		COMPLETE
};

class SentenceManager
{
private:
		GameEngine* m_game;
		BicolGrammar::Sentence m_currentSentence;
		bool m_selectingFirstEntity;
		std::shared_ptr<Entity> m_selectedEntity;

		std::vector<std::shared_ptr<Entity> m_currentTileEntities;
		int m_currentTileEntity;
		int m_sentencingPage;

		// case marking
		std::vector<Case> m_availableCases;
		int m_currentCaseIndex;

		// pronouns
		std::vector<std::string> m_pronounOptions;
		int m_currentPronounIndex;
		int m_pronounPage;

		//verbs
		std::vector<std::string> m_availableVerbs;
		int m_currentVerbIndex;
		int m_verbPage;

		//conjugation
		std::vector<std::string> m_availableVoices;
		int m_currentVoiceIndex;
		bool m_selectingVice;

public:
		SentenceManager(GameEngine* game);

		struct SentenceValidator
		{
				bool isValid = false;
				std::string errorMessage;
		};

		SentenceValidator  validateSentence(const BicolGrammar::Sentence& sentence);
		void executeSentence(const BicolGrammar::Sentence& sentence);

		using VerbAction = void(SentenceManager::*)(const BicolGrammar::Sentence& sentence);
		std::unordered_map<std::string, VerbAction> m_verbActionMap;

		void initializeVerbActions();

		//	void verb_laog(const BicolGrammar::Sentence& sentence); we separate them into their own class
		//	void verb_kaulay(const BicolGrammar::Sentence& sentence);

		bool isPlayerInSentence(const BicolGrammar::Sentence& sentence);

		void startSentencing(std::vector<std::shared_ptr<Entity>> tileEntities);
		void handleInput(ActionName action);
		void render(sf::RenderWindow& window, const sf::Font& font);
		bool isComplete() const;
		BicolGrammar::Sentence getSentence() const;
		void reset();

		SentencingState getCurrentState() const;
		std::string getHelpText() const;
};
