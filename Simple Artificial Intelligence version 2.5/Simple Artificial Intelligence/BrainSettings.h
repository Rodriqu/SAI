#pragma once
#include <vector>
#include "InputAIStruct.h"

struct BrainSettings
{
	std::vector <ENUM::InputAI> Input;
	
	bool RandomWeights = false;

	bool InputFreeNeuron = false;
	bool GlobalFreeNeuron = false;

	//comment
	std::vector <int> HiddenNeurons;
};