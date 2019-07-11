#pragma once
#include <SFML\Graphics.hpp>
#include "ObstacleSettings.h"

#define SIZE 10

class ObstacleControl
{
private:

	//-------- First element is closest to the left wall
	sf::RectangleShape *obstacle[SIZE]; 

	//-------- Settings for Generator()
	ObstacleSettings Settings;

	//---------Generate obstacle from algorithm   min_d and max_d are distances to previous obstacle  
	sf::RectangleShape * Generator(int i);
	
	//-----------Adding obstacle form Generator()  
	void NewObstacle(int i);

	//------- Deletes first (closest one) obstacle in array and move elements in array to first elemetn and on the last element generates new obstacle 
	void DeleteObstacle();

	//--------- Moving all obstacles towards the player (left wall) by x 
	void Move(float x);
public:
	
	//--------Generates array of elements with default Settings
	ObstacleControl();

	//-----------Generates array of elements with settings
	ObstacleControl(ObstacleSettings settings);

	//--------------delete all obstacles
	~ObstacleControl();

	//--------Checks if some obstacle is behind left wall if it is then delete this element and make new
	void Update(float x);  // x is distance traveled by them in one frame

	//---------draw obstacles on screen
	void Draw(sf::RenderWindow & m_window);

	//----------restarting obstacle array // generating new array
	void Restart();

	//---------load settings
	void LoadSettings(ObstacleSettings settings);

	//------------ returns y(first or second or third etc.) closest to X coordinate (from right side) obstacle
	sf::FloatRect getNthToX(float x, int n) const;

	//------------overlodaing this operator because array has pointers
	void operator=(const ObstacleControl &ob);
};

