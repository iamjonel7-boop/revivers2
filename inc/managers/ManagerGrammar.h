#pragma once

#include "Grammar.h"
#include <unordered_map>

class GrammarManager
{
private:
		std::unordered_map<std::string, std::unique_ptr<Grammar>> grammars;

public:
		void registerGrammar(std::unique_ptr<Grammar> grammar)
		{
				grammars[grammar->getLanguageName()] = std::move(grammar);
		}

		Grammar* getGrammar(const std::string& lang)
		{
				return grammars[lang].get();
		}
};
