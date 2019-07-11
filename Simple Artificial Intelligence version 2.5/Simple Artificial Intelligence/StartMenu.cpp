#include "StartMenu.h"

#define BACKGROUND_COLOR sf::Color(92, 96, 95, 180)
#define CHAR_SIZE 20
#define SIZE sf::Vector2f(200, 50)

#define CHAR_SIZE_SET 16
#define SIZE_SET sf::Vector2f(175, 25)

#define MAX_SPEED_RATIO 10.f
#define MAX_GRAVITY 100.f

//-------------------------------------------------------------------------------------------------------------------------------------------

StartMenu::StartMenu(sf::Font & font, float speed, float sRatio, float gravity, int population) : Speed(speed), Gravity(gravity), SpeedRatio(sRatio), Population(population), NeuralMenu(font), ObstacleMenu(font), ChangeState(font, CHAR_SIZE, "OBSTACLES", sf::Vector2f(1000,10), SIZE)
{
	GameChanging.push_back(ChangeButton(font, CHAR_SIZE_SET, "-", "+", sf::Vector2f(100, 530), SIZE_SET));
	GameChanging[0].setText("Starting Speed");

	GameChanging.push_back(ChangeButton(font, CHAR_SIZE_SET, "-", "+", sf::Vector2f(100, 600), SIZE_SET));
	GameChanging[1].setText("Speed Acceleration");

	GameChanging.push_back(ChangeButton(font, CHAR_SIZE_SET, "-", "+", sf::Vector2f(100, 670), SIZE_SET));
	GameChanging[2].setText("Gravity");

	GameChanging.push_back(ChangeButton(font, CHAR_SIZE, "-", "+", sf::Vector2f(100 + 240, 600), SIZE));
	GameChanging[3].setText("Population Size");

	

	Background.setSize(sf::Vector2f(1280, 720));
	Background.setFillColor(BACKGROUND_COLOR);

	GameChanging[0].setValue(speed);
	GameChanging[1].setValue(std::to_string(sRatio).substr(0, 3));

	int k = 0;
	if (Gravity >= 10.f) k = 1;
	GameChanging[2].setValue(std::to_string(Gravity).substr(0, 3 + k));

	GameChanging[3].setValue(population);

	CanStart = 0;

	Start = new ClickButton(font, CHAR_SIZE, "START SIMULATION", sf::Vector2f(1000, 600), SIZE);

	MenuState = NEURAL;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool StartMenu::Update(sf::Vector2i mousePosition, bool mouseLeft)
{
	for (int i = 0; i < GameChanging.size(); i++)
	{
		if (GameChanging[i].CheckBoundsRight(mousePosition))
		{
			if (mouseLeft)
			{
				if (i == 0)
				{
					if (Speed >= 100)
						Speed += 20;
					else if (Speed >= 30)
						Speed += 10;
					else if (Speed >= 10)
						Speed += 5;
					else if(Speed >= 1)
						Speed += 1;
					GameChanging[i].setValue(Speed);
				}
				else if (i == 1)
				{
					if(SpeedRatio < MAX_SPEED_RATIO)
						SpeedRatio += 0.1f;

					GameChanging[i].setValue(std::to_string(SpeedRatio).substr(0, 3));
				}
				else if (i == 2)
				{
					if(Gravity < MAX_GRAVITY)
						Gravity += 0.2f;

					int k = 0;

					if (Gravity >= 10.f) k = 1;
					GameChanging[i].setValue(std::to_string(Gravity).substr(0, 3 + k));
				}
				else if (i == 3)
				{
					if (Population >= 400)
						Population += 100;
					else if (Population >= 200)
						Population += 50;
					else if (Population >= 50)
						Population += 10;
					else if (Population >= 20)
						Population += 5;

					GameChanging[i].setValue(Population);
				}
			}
		}
		
		if (GameChanging[i].CheckBoundsLeft(mousePosition))
		{
			if (mouseLeft)
			{
				if (i == 0)
				{
					if (Speed > 100)
						Speed -= 20;
					else if (Speed > 30)
						Speed -= 10;
					else if (Speed > 10)
						Speed -= 5;
					else if( Speed > 1)
						Speed -= 1;
					GameChanging[i].setValue(Speed);
				}
				else if (i == 1)
				{
					if(SpeedRatio > 0.f)
						SpeedRatio -= 0.1f;

					GameChanging[i].setValue(std::to_string(SpeedRatio).substr(0, 3));
				}
				else if (i == 2)
				{
					if(Gravity > 0.2f)
						Gravity -= 0.2f;

					int k = 0;
					if (Gravity >= 10.f) k = 1;
					GameChanging[i].setValue(std::to_string(Gravity).substr(0, 3 + k));
				}
				else if (i == 3)
				{
					if (Population > 400)
						Population -= 100;
					else if (Population > 200)
						Population -= 50;
					else if (Population > 50)
						Population -= 10;
					else if (Population > 20)
						Population -= 5;
					GameChanging[i].setValue(Population);
				}
			}
		}
	}

	if (MenuState == NEURAL)
		NeuralMenu::Update(mousePosition, mouseLeft);
	else
		ObstacleMenu::Update(mousePosition, mouseLeft);
	
	if(ChangeState.CheckBounds(mousePosition))
		if (mouseLeft)
		{
			if (MenuState == NEURAL)
			{
				ChangeState.setText("NEURAL NETWORK");
				MenuState = OBSTACLE;
			}
			else
			{
				ChangeState.setText("OBSTACLES");
				MenuState = NEURAL;
			}
		}
	
	if(Start->CheckBounds(mousePosition))
		if (mouseLeft)
			if (CanStart > 0)
			{
				ObstacleMenu::setLastUsed();
				return true;
			}

	return false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void StartMenu::Draw(sf::RenderWindow & m_window)
{
	m_window.draw(Background);
	
	if (MenuState == NEURAL)
		NeuralMenu::Draw(m_window);
	else
		ObstacleMenu::Draw(m_window);

	for(int i = 0; i < GameChanging.size(); i++)
		GameChanging[i].Draw(m_window);	

	ChangeState.Draw(m_window);
	Start->Draw(m_window);
}

