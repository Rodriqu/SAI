#pragma once
#include "SFML\Graphics.hpp"
#include "GameState.h"

struct InputUser
{
	bool Left;
	bool Right;

	bool M;
	bool O;
	bool N;
	bool P;

	bool Space;

	sf::Vector2i Mouse;

	bool MouseLeft;
};

class Settings
{
private:
	InputUser Input;

	float TimeSpeed;
	bool Pause;
	int NextChosen;
public:
	Settings();

	void Update(STATE::GameState state);

	InputUser & getInputUser();

	int getNextChosen() { return NextChosen; }
	bool isPause() { return Pause; }
	float getTimeSpeed() { return TimeSpeed; }
};