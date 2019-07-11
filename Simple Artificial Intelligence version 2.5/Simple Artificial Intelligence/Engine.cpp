#include "Engine.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

Engine::Engine() 
{
	m_window.create(sf::VideoMode(1280, 720), "Simple A.I.");

	if (!font.loadFromFile("arial.ttf"))
		m_window.close();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Engine::Input(InputUser & input)
{
	sf::Event event;

	while (m_window.pollEvent(event))
	{

		input.Mouse = sf::Mouse::getPosition(m_window);

		switch (event.type)
		{
		case sf::Event::Closed:
			m_window.close();
			break;

		case sf::Event::KeyReleased:
			switch (event.key.code)
			{
			case sf::Keyboard::Right:
				input.Right = true;
				break;

			case sf::Keyboard::Left:
				input.Left = true;
				break;

			case sf::Keyboard::N:
				input.N = true;
				break;

			case sf::Keyboard::P:
				input.P = true;
				break;

			case sf::Keyboard::Space:
				input.Space = true;
				break;
				
			case sf::Keyboard::O:
				input.O = true;
				break;

			case sf::Keyboard::M:
				input.M = true;
				break;
			}
			break;

		case sf::Event::MouseButtonPressed:
			switch (event.key.code)
			{
			case sf::Mouse::Left:
				input.MouseLeft = true;
				break;
			}
			break;
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

sf::Font & Engine::getFont()
{
	return font;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float Engine::CalculateVelocity(float g, float time, float velocity)
{
	return velocity - g*time;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float Engine::CalculateDistance(float g, float time, float velocity)
{
	return (-velocity * time) + (g*time*time / 2.f);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float Engine::HorizontalMovement(float speed, float time)
{
	return speed * time;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool Engine::IsCollision(sf::FloatRect s, sf::FloatRect ob)
{
	if (s.intersects(ob)) return true;
	return false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool Engine::IsWindowOpen()
{
	return m_window.isOpen(); 
}

//-------------------------------------------------------------------------------------------------------------------------------------------

sf::RenderWindow & Engine::getWindow()
{
	return m_window;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Engine::Clear()
{
	m_window.clear(sf::Color::White);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Engine::Draw(sf::Drawable &d)
{
	m_window.draw(d);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void Engine::Display()
{
	m_window.display();
}