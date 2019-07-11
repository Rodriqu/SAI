#pragma once
#include <SFML\Graphics.hpp>
#include "Settings.h"

class Engine
{
private:
	//-----------------handles window
	sf::RenderWindow m_window;
	
	//-----------------handle font
	sf::Font font;

public:

	//----------------setting window and loading font
	Engine();

	//-------------------checking inputs
	void Input(InputUser & input);

	//----------------font getter
	sf::Font & getFont();

	//------------------Calculating movements an velocities in y and x directions
	float CalculateVelocity(float g, float time, float velocity);
	float CalculateDistance(float g, float time, float velocity);
	float HorizontalMovement(float speed, float time);
	
	//--------------------checking if there IS a collision		this only checks if in this positions there is a collision   it doesn't check if shapes "jumped" each other         
	bool IsCollision(sf::FloatRect s, sf::FloatRect ob);

	//---------------------return true if m_window is open
	bool IsWindowOpen();

	//------------------------return m_window
	sf::RenderWindow & getWindow();

	//------------------ clearing screen drawing things and displaying it             IT MUST BE CALLED IN THIS WAY (first Clear then some Draws or drawing with getWindow() and then Display)
	void Clear();
	void Draw(sf::Drawable &d);
	void Display();
};