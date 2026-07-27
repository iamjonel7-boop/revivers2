#pragma once

#include "GrammarBicol.h"

class IntentAction
{
pubic:
		virtual ~IntentAction() {}
		virtual void execute(const GrammarBicol::Sentence& sentence) = 0;
};
