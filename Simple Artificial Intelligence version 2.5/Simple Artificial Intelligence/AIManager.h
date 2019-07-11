#pragma once
#include "AIsControl.h"
#include "AIsDisplay.h"
#include "AIBrainDisplay.h"

class AIManager : private AIsControl, public AIsDisplay
{
private:
	AIBrainDisplay BrainDisplay;

	int ChosenAI;
public:
	AIManager(sf::Font & font, sf::Vector2f size, float posX, std::vector <std::string> inputName, BrainSettings & bSettings, int populationSize, int generation = 0);
	
	bool Update(const ObstacleControl & obstacle, float time, float gravity, float score);

	void DrawBrain(sf::RenderWindow & m_window);

	void ChangeChosen(int n);
};