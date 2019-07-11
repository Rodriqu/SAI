#pragma once
#include <SFML\Graphics.hpp>
#include <vector>

const int A_SIZE = 10;

class AIsDisplay
{
private:
	sf::RectangleShape RectShape;
	
	sf::Text Text;

	std::vector <float> PositionY;

	float Average;
	float AverageSIZE[A_SIZE] = { 0 };

	int Generation;

	void DrawText(sf::RenderWindow & m_window);

	void setAverage(int score);

protected:
	void Update(bool isNextGeneration, const std::vector <float> & posY, int score);

public:
	AIsDisplay(sf::Font & font, sf::Vector2f size, float posX, int generation = 0);

	void Draw(sf::RenderWindow & m_window);
};