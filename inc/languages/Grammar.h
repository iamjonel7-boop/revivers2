#pragma once

#include <string>
#include <vector>
#include <unordered_map>

enum class Aspect
{
		PERFECTIVE,
		IMPERFECTIVE,
		CONTEMPLATIVE
};

enum class Voice
{
		ACTOR,
		PATIENT,
		LOCATIVE
};

enum class Case
{
		DIRECT,
		INDIRECT,
		OBLIQUE
};

class Grammar
{
public:
		virtual ~Grammar(){}

		std::unordered_map<std::string, Aspect> m_aspects;
		std::unordered_map<std::string, Voice> m_voices;
		std::unordered_map<std::string, Case> m_cases;

		//return the address of name but it should be read only
		virtual std::string getLanguageName() const = 0;

		virtual void printAspects() = 0;
		virtual void printVoices() = 0;
		virtual void printCases() = 0;

};
