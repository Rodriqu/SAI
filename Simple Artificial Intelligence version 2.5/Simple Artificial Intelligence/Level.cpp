#include "Level.h"
#include "ObstacleSettingsManager.h"
#include <string>
#include <iostream>

//-------------------------------------------------------------------------------------------------------------------------------------------

Level::Level(float g, float startingSpeed, float sRatio) : gravity(g), gameSpeed(startingSpeed), startSpeed(startingSpeed), speedRatio(sRatio), score(0)
{
	textScore.setFont(engine.getFont());
	textScore.setCharacterSize(20);
	textScore.setFillColor(sf::Color::Black);

	FPS = textScore;
	FPS.setPosition(1180, 0);

	ObstacleSettingsManager fm;
	if (!fm.LoadLastUsed()) std::cout << "NIE WCZYTANO";
	obstacles = ObstacleControl(fm.getSettings());

	gamestate = STATE::START_MENU;
	sm = new StartMenu(engine.getFont(), startingSpeed, speedRatio, gravity, 200);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::GameLoop()
{
	sf::Clock fpsClock;
	
	m_clock.restart();
	while (engine.IsWindowOpen())
	{
		engine.Input(settings.getInputUser());

		Update(fpsClock);

		Draw();
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::Update(sf::Clock & fpsClock)
{	
	UpdateFPS(fpsClock.restart().asSeconds());

	switch (gamestate)
	{
	case STATE::GAME:
		UpdateGame();
		break;
		
	case STATE::GAME_MENU:
		UpdateGameMenu();
		break;

	case STATE::START_MENU:
		UpdateStartMenu();
		break;
	}

	settings.Update(gamestate);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::UpdateGame()
{
	float time;
	if (!settings.isPause())
	{

		time = settings.getTimeSpeed() * m_clock.restart().asSeconds() * 10.f;

		UpdateScore(time / 10.f);
		UpdateSpeed(time);
	
		if (settings.getNextChosen() != 0) ai->ChangeChosen(settings.getNextChosen());

		obstacles.Update(engine.HorizontalMovement(gameSpeed, time));

		if (ai->Update(obstacles, time, gravity, score)) Restart();
	}
	else
	{
		UpdateScore(0);
		m_clock.restart();
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::UpdateGameMenu()
{

}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::UpdateStartMenu()
{
	float time = m_clock.restart().asSeconds() * 10.f;
	obstacles.Update(engine.HorizontalMovement(gameSpeed, time));

	startSpeed = sm->getStartingSpeed();
	gameSpeed = startSpeed;
	obstacles.LoadSettings(sm->getObstacleSettings());

	if (sm->Update(settings.getInputUser().Mouse, settings.getInputUser().MouseLeft))
	{
		gamestate = STATE::GAME;

		speedRatio = sm->getSpeedRatio();
		gravity = sm->getGravity();


		ai = new AIManager(engine.getFont(), sf::Vector2f(20, 30), 50, sm->getNames(), sm->getBrainSettings(), sm->getPopulationSize());
		delete sm;
		Restart();
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::UpdateFPS(float time)
{
	FPS.setString("FPS: " + std::to_string((int)(1.f / time)));
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::UpdateSpeed(float time)
{
	gameSpeed += time * speedRatio;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Level::UpdateScore(float time)
{
	score += time;
	textScore.setString("SCORE " + std::to_string((int)score));
}

//-------------------------------------------------------------------------------------------------------------------------------------------


void Level::Draw()
{
	engine.Clear();

	

	switch (gamestate)
	{
	case STATE::GAME:
		ai->Draw(engine.getWindow());
		obstacles.Draw(engine.getWindow());
		ai->DrawBrain(engine.getWindow());
		textScore.setFillColor(sf::Color::Black);
		engine.Draw(textScore);
		if (settings.isPause())
		{
			textScore.setFillColor(sf::Color::Red);
			textScore.setString("PAUSE");
		}
		else
			textScore.setString(std::to_string(settings.getTimeSpeed()).substr(0,4) + "x");
		textScore.setPosition(1000, 0);
		engine.Draw(textScore);
		textScore.setPosition(0, 0);
		engine.Draw(FPS);
		break;

	case STATE::GAME_MENU:
		
		break;

	case STATE::START_MENU:
		obstacles.Draw(engine.getWindow());
		sm->Draw(engine.getWindow());
		break;
	}

	engine.Display();
}

//-------------------------------------------------------------------------------------------------------------------------------------------


void Level::Restart()
{
	obstacles.Restart();

	score = 0;
	gameSpeed = startSpeed;

	textScore.setPosition(0, 0);

	m_clock.restart();
}


Level::~Level()
{
	delete ai;
}