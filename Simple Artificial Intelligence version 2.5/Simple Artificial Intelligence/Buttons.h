#pragma once
#include <SFML\Graphics.hpp>


class ClickButton
{
private:
	sf::RectangleShape Shape;
	sf::Text Text;

	bool Active;
	bool Highlighted;

	float MiddlePosX;
public:
	ClickButton(sf::Font & font, int charSize, std::string s, sf::Vector2f position, sf::Vector2f size);

	void setText(std::string s);

	bool IsActive() { return Active; }
	void setActive(bool a) { Active = a; }

	bool CheckBounds(sf::Vector2i point);

	void Draw(sf::RenderWindow & m_window);
};

class ChangeButton
{
private:
	ClickButton *Left, *Right;
	sf::Text Text;
	sf::Text Value;

	float MiddlePosX;
public:
	ChangeButton(sf::Font & font, int charSize, std::string sLeft, std::string sRight, sf::Vector2f position, sf::Vector2f size);

	void setText(std::string s);
	void setValue(int v);
	void setValue(std::string s);
	void setLeftText(std::string s) { Left->setText(s); }
	void setRightText(std::string s) { Right->setText(s); }

	bool CheckBoundsLeft(sf::Vector2i point) { return Left->CheckBounds(point); }
	bool CheckBoundsRight(sf::Vector2i point) { return Right->CheckBounds(point); }

	std::string getValue() { return Value.getString(); }
	

	void Draw(sf::RenderWindow & m_window);
};