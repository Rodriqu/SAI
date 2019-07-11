#include "Obstacle.h"
#include <cstdlib>
#include <filesystem>


//-------------------------------------------------------------------------------------------------------------------------------------------

ObstacleControl::ObstacleControl()
{
	for (int i = 0; i < SIZE; i++)
		NewObstacle(i);
}

//--------------------------------------------------------------------------------------------------------------------------------------------

ObstacleControl::ObstacleControl(ObstacleSettings settings)
{
	Settings = settings;

	for (int i = 0; i < SIZE; i++)
		NewObstacle(i);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

ObstacleControl::~ObstacleControl()
{
	for (int i = 0; i < SIZE; i++)
		delete obstacle[i];
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::Update(float x)
{
	Move(x);

	if (obstacle[0]->getGlobalBounds().left + obstacle[0]->getGlobalBounds().width < 0)
		DeleteObstacle();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::Draw(sf::RenderWindow & m_window)
{
	for (int i = 0; i < SIZE; i++)
		m_window.draw(*obstacle[i]);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::Restart()
{
	for (int i = 0; i < SIZE; i++)
		delete obstacle[i];

	for(int i = 0; i < SIZE; i++)
		NewObstacle(i);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::LoadSettings(ObstacleSettings settings)
{
	Settings = settings;

	for (int i = 0; i < SIZE; i++)
	{
		if (obstacle[i]->getGlobalBounds().left > 1280)
		{
			if (i != 9)
			{
				for (int j = i + 1; j < SIZE; j++)
					delete obstacle[j];

				for (int j = i + 1; j < SIZE; j++)
					NewObstacle(j);
			}
			else
			{
				delete obstacle[i];
				NewObstacle(i);
			}
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

sf::FloatRect ObstacleControl::getNthToX(float x, int n) const
{
	for (int i = 0; i < SIZE; i++)
	{
		if (obstacle[i]->getGlobalBounds().left + obstacle[i]->getGlobalBounds().width > x)
		{
			if(n - 1 + i < SIZE) return obstacle[i + n - 1]->getGlobalBounds();
			else return obstacle[SIZE - n + 1- i]->getGlobalBounds();
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::operator=(const ObstacleControl &ob)
{
	for (int i = 0; i < SIZE; i++)
	{
		obstacle[i] = new sf::RectangleShape;
		*obstacle[i] = *ob.obstacle[i];
	}
	Settings = ob.Settings;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

sf::RectangleShape * ObstacleControl::Generator(int i)
{
	int variant = 1;
	if (rand() % 100 >= 100 - Settings.ChanceForFirstVariant) variant = 0;

	int prev_height, prev_posx, prev_posy, prev_width;
	int d, h, w, toGround = 0;

	if (i == 0) prev_height = prev_posx = prev_posy = prev_width = 0;
	else
	{
		prev_width = obstacle[i - 1]->getSize().x;
		prev_height = obstacle[i - 1]->getSize().y;

		prev_posx = obstacle[i - 1]->getPosition().x;
		prev_posy = obstacle[i - 1]->getPosition().y;
	}

	h = rand() % (Settings.Max_Height[variant] - Settings.Min_Height[variant] + 1) + Settings.Min_Height[variant];
	w = rand() % (Settings.Max_Width[variant] - Settings.Min_Width[variant] + 1) + Settings.Min_Width[variant];

	if(rand() % 100 >=  100 - Settings.ChanceFloating[variant])
	{
		toGround = rand() % (Settings.Max_DistanceToGround[variant] - Settings.Min_DistanceToGround[variant] + 1) + Settings.Min_DistanceToGround[variant];
	}
		
	if (i == 0) d = 1000;
	else if (Settings.Max_DistanceToObstacle[variant] != Settings.Min_DistanceToObstacle[variant])
	{
		d = (rand() % 3 + 1) * (rand() % prev_height + 1);
		if (Settings.Max_DistanceToObstacle[variant] - d > 0)
		{
			if(Settings.Max_DistanceToObstacle[variant] - d - Settings.Min_DistanceToObstacle[variant] + 1 != 0)
				d += rand() % (Settings.Max_DistanceToObstacle[variant] - d - Settings.Min_DistanceToObstacle[variant] + 1) + Settings.Min_DistanceToObstacle[variant];
			else d = Settings.Max_DistanceToObstacle[variant];
		}
		else
			d = Settings.Max_DistanceToObstacle[variant];
	}
	else d = Settings.Max_DistanceToObstacle[variant];

	sf::RectangleShape * ob = new sf::RectangleShape;
	if (rand() % 100 >= 100 - Settings.ChanceSlightlyFloating[variant])
	{
		ob->setPosition(d + prev_posx + prev_width, 720 - h - toGround - (rand() % (Settings.Max_SlightlyFloatingDistance[variant] - Settings.Min_SlightlyFloatingDistance[variant] + 1) + Settings.Min_SlightlyFloatingDistance[variant]));
	}
	else
		ob->setPosition(d + prev_posx + prev_width, 720 - h - toGround);

	ob->setSize(sf::Vector2f(w, h));
	

	return ob;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::NewObstacle(int i)
{                
	obstacle[i] = Generator(i);
	obstacle[i]->setFillColor(sf::Color::Black);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::DeleteObstacle()
{
	delete obstacle[0];

	for (int i = 1; i < SIZE; i++)
		obstacle[i - 1] = obstacle[i];

	NewObstacle(SIZE - 1);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleControl::Move(float x)
{
	for (int i = 0; i < SIZE; i++)
		obstacle[i]->setPosition(obstacle[i]->getPosition().x - x, obstacle[i]->getPosition().y);
}