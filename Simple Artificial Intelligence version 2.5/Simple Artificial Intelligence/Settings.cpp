#include "Settings.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

Settings::Settings()
{
	Input.P = false;
	Input.Left = false;
	Input.MouseLeft = false;
	Input.N = false;
	Input.Right = false;
	Input.Space = false;
	Input.M = false;
	Input.O = false;

	Input.Mouse = sf::Vector2i(0, 0);

	TimeSpeed = 1;
	Pause = false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Settings::Update(STATE::GameState state)
{
	if (Input.P && state == STATE::GAME)
	{
		NextChosen = -1;
		Input.P = false;
	}
	else if (Input.Left && state == STATE::GAME)
	{
		if (!Pause)
		{
			TimeSpeed -= 1;
			if (TimeSpeed == 0) TimeSpeed = -1;
		}
		Input.Left = false;
	}
	else if (Input.MouseLeft )
	{
		Input.MouseLeft = false;
	}
	else if (Input.N && state == STATE::GAME)
	{
		NextChosen = 1;
		Input.N = false;
	}
	else if (Input.Right && state == STATE::GAME)
	{
		if (!Pause)
		{
			TimeSpeed += 1;
			if (TimeSpeed == 0) TimeSpeed = 1;
		}
		Input.Right = false;
	}
	else if (Input.Space && state == STATE::GAME)
	{
		Pause = !Pause;
		Input.Space = false;
	}
	else if (Input.O && state == STATE::GAME)
	{
		NextChosen = -10;
		Input.O = false;
	}
	else if (Input.M && state == STATE::GAME)
	{
		NextChosen = 10;
		Input.M = false;
	}
	else
	{
		NextChosen = 0;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

InputUser & Settings::getInputUser()
{
	return Input;
}
