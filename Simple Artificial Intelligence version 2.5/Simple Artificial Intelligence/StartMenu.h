#pragma once
#include <SFML\Graphics.hpp>
#include "NeuralMenu.h"
#include "ObstacleMenu.h"

enum State{NEURAL, OBSTACLE};

class StartMenu : public NeuralMenu, public ObstacleMenu
{
private:
	float Speed, Gravity, SpeedRatio;

	int Population;

	sf::RectangleShape Background;

	std::vector <ChangeButton> GameChanging;

	ClickButton *Start;
	ClickButton ChangeState;

	State MenuState;

public:
	StartMenu(sf::Font & font, float speed, float sRatio, float gravity, int population);

	bool Update(sf::Vector2i mousePosition, bool mouseLeft);

	void Draw(sf::RenderWindow & m_window);

	float getStartingSpeed() { return Speed; }

	float getSpeedRatio() { return SpeedRatio; }

	float getGravity() { return Gravity; }

	int getPopulationSize() { return Population; }

	~StartMenu() { delete Start; }
};