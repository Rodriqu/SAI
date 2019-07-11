#pragma once
#include <vector>
#include "BrainSettings.h"
#include "NodeList.h"

class AIBrain
{
private:
	float *Weights;
	NodeList Nodes;

	int NodesSize;
	int WeightsSize;
	int FirstLayer;
protected:
	bool UpdateAIBrain(std::vector <float> & inputs);
public:
	AIBrain(BrainSettings & bSettings);

	void Random();

	const std::vector <float> getWeights();
	float getWeight(int i);
	void setWeight(int i, float value);

	~AIBrain();
};