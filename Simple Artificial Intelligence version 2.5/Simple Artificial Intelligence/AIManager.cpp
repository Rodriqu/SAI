#include "AIManager.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

AIManager::AIManager(sf::Font & font, sf::Vector2f size, float posX, std::vector <std::string> inputName, BrainSettings & bSettings, int populationSize, int generation) :
	AIsControl(size, posX, populationSize, bSettings),
	AIsDisplay(font, size, posX, generation),
	BrainDisplay(font, inputName, bSettings)
{
	ChosenAI = 0;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool AIManager::Update(const ObstacleControl & obstacle, float time, float gravity, float score)
{
	bool nextGen = AIsControl::Update(obstacle, time, gravity, score);

	if(getPositionsY(0).size() != 0)
		while (!isChosenAlive(ChosenAI))
		{
			ChosenAI++;
			if (ChosenAI >= getPopulationSize()) ChosenAI = 0;
		}
	else ChosenAI = 0;

	
	AIsDisplay::Update(nextGen, getPositionsY(ChosenAI), score);
	BrainDisplay.Update(getChosenWeights(ChosenAI), getWeightsQuantity(ChosenAI));

	return nextGen;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIManager::DrawBrain(sf::RenderWindow & m_window)
{
	BrainDisplay.Draw(m_window);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIManager::ChangeChosen(int n)
{
	int i = 0;
	int a;

	if (n > 0) a = 1;
	else a = -1;

	ChosenAI += a;
	if (getPopulationSize() <= ChosenAI) ChosenAI = 0;
	else if (ChosenAI < 0) ChosenAI = getPopulationSize() - 1;
	while (!isChosenAlive(ChosenAI))
	{
		ChosenAI += a;
		if (ChosenAI >= getPopulationSize())
		{
			ChosenAI = 0;
			if (i > 0) break;
			i++;	
		}
		else if (ChosenAI < 0)
		{
			ChosenAI = getPopulationSize() - 1;
			if (i > 0) break;
			i++;
		}
	}

	if (n != a) ChangeChosen(n - a);
}