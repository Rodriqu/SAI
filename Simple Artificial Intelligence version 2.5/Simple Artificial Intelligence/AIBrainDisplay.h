#pragma once
#include <SFML\Graphics.hpp>
#include "BrainSettings.h"

class AIBrainDisplay
{
private:
	sf::Text Text;
	sf::RectangleShape Node;

	std::vector <std::string> InputName;

	std::vector <float> Weights;
	std::vector <int> WeightQuantity;

	std::vector < std::vector < float > > NodePositions;

	int PositionX;
	int NodeSize = 15;
	bool GlobalFree;
	bool InputFree;
public:
	AIBrainDisplay(sf::Font & font, const std::vector <std::string> & inputName, const BrainSettings & bSettings);
	AIBrainDisplay(sf::Font & font, const std::vector <std::string> & inputName);
	AIBrainDisplay(sf::Font & font);

	void Initialize(const BrainSettings & bSettings);

	void Update(const std::vector <float> weights, const std::vector <int> & weightQuantity);
	void Update(const std::vector <float> weights);

	void Draw(sf::RenderWindow & m_window);

	void ChangeNames(const std::vector <std::string> & inputName);
};