#pragma once
#include <SFML\Graphics.hpp>
#include "Obstacle.h"
#include "AIManager.h"
#include "Engine.h"
#include "GameState.h"
#include "StartMenu.h"

class Level
{
private:

	//---------------Horizontal velocity of player (of sf::view)
	float gameSpeed;

	//-----------------World speed on start or after restart
	float startSpeed;

	//------------ How much speed gameSpeed gain  in one second
	float speedRatio;

	//--------------Vertical acceleartion
	float gravity;

	//-------------How long are players alive in seconds
	float score;

	Settings settings;

	STATE::GameState gamestate;

	//------------text for displaying score
	sf::Text textScore;

	sf::Text FPS;

	StartMenu * sm;
	//-------------obstacles holds all obstacles        and engine controls window, drawing and physics
	ObstacleControl obstacles;
	AIManager *ai;
	Engine engine;

	//------------How long is one frame
	sf::Clock m_clock;

	void UpdateFPS(float time);

	//-------------Increasing gameSpeed
	void UpdateSpeed(float time);

	//------------After one second add one point and update textScore
	void UpdateScore(float time);

	void UpdateGame();
	void UpdateGameMenu();
	void UpdateStartMenu();

	//------------Updating and drawing
	void Update(sf::Clock & fpsClock);
	void Draw();
	
	//------------Restarting game when player dies
	void Restart();
public:

	//--------------------set gravity    starting speed of game     speedRatio    and restarting clock and set font for textScore
	Level(float g = 9.8f, float startingSpeed = 20.f, float sRatio = 0.1f);

	//------------------main game loop
	void GameLoop();

	~Level();
};

//TODO: interface for the text on the top of window 