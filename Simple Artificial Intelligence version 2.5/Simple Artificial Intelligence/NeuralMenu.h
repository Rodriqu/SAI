#pragma once
#include "Buttons.h"
#include "InputID.h"
#include "AIBrainDisplay.h"
#include "BrainSettings.h"

#define MAX_LAYERS 6
#define MAX_NEURONS 8


class NeuralMenu
{
private:
	InputID Inputs;

	std::vector <std::string> Names;

	int Layer = 1;
	int Neurons[MAX_LAYERS] = {};

	AIBrainDisplay BrainDisplay;

	struct Buttons
	{
		std::vector <ClickButton> InputClick;
		std::vector <ChangeButton> InputChange;

		std::vector <ClickButton> WeightsClick;

		std::vector <ChangeButton> Layers;

		void CreateButtons(sf::Font & font, std::vector <std::vector <std::string> > tab);
		void Draw(sf::RenderWindow & m_window);
	};

	Buttons Button;

protected:
	void Update(sf::Vector2i mousePosition, bool mouseLeft);

	void Draw(sf::RenderWindow & m_window);

	int CanStart;

public:
	NeuralMenu(sf::Font & font);

	std::vector <std::string> & getNames() { return Names; }

	BrainSettings getBrainSettings();
};