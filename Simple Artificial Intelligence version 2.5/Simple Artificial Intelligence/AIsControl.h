#pragma once
#include "AI.h"
#include "Obstacle.h"
#include "BrainSettings.h"

class AIsControl
{
private:

	std::vector <AI*> AIs;

	std::vector <ENUM::InputAI> Input;

	sf::FloatRect Shape;

	void Sort();
	void Mutate();

	void NextGen();

	void InputUpdate(const ObstacleControl & obstacle);

	int WeightsSize;

public:
	AIsControl(sf::Vector2f size, float posX, int populationSize, BrainSettings & bSettings);

	bool Update(const ObstacleControl & obstacle, float time, float gravity, float score);

	bool isChosenAlive(int ch) { return AIs[ch]->getIsAlive(); }

	int getPopulationSize() { return AIs.size(); }

	std::vector <float> getPositionsY(int ch);

	const std::vector <float> getChosenWeights(int ch);

	std::vector <int> getWeightsQuantity(int ch);

	~AIsControl();
};