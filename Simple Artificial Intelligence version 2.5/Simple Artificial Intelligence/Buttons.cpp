#include "Buttons.h"
#include "ButtonColors.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

ClickButton::ClickButton(sf::Font & font, int charSize, std::string s, sf::Vector2f position, sf::Vector2f size)
{
	Text.setFont(font);
	Text.setFillColor(TEXT_COLOR);
	Text.setString(s);
	Text.setCharacterSize(charSize);

	Shape.setSize(size);
	Shape.setPosition(position);
	Shape.setOutlineThickness(1);
	Shape.setOutlineColor(OUTLINE_COLOR);
	
	Active = false;
	Highlighted = false;

	MiddlePosX = position.x + size.x/2.f;

	Text.setPosition(position.x - Text.getGlobalBounds().width / 2.f + size.x /2.f, position.y - Text.getGlobalBounds().height + size.y/2.f);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ClickButton::Draw(sf::RenderWindow & m_window)
{
	if (Active) Shape.setFillColor(ACTIVATED_COLOR);
	else Shape.setFillColor(NOT_ACTIVATED_COLOR);

	if (Highlighted) Shape.setFillColor(HIGHLIGHTED_COLOR);

	m_window.draw(Shape);
	m_window.draw(Text);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ClickButton::setText(std::string s)
{
	Text.setString(s);

	Text.setPosition(MiddlePosX - Text.getGlobalBounds().width / 2.f, Text.getPosition().y);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool ClickButton::CheckBounds(sf::Vector2i point)
{
	bool temp = Shape.getGlobalBounds().contains(point.x, point.y);
	if (temp) Highlighted = true;
	else Highlighted = false;

	return temp;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

ChangeButton::ChangeButton(sf::Font & font, int charSize, std::string sLeft, std::string sRight, sf::Vector2f position, sf::Vector2f size)
{
	int x = size.x / 2;

	Left = new ClickButton(font, charSize, sLeft, position, sf::Vector2f(x, size.y));
	Right = new ClickButton(font, charSize, sRight, sf::Vector2f(position.x + x, position.y), sf::Vector2f(x, size.y));
	
	Text.setFont(font);
	Text.setFillColor(TEXT_COLOR);
	Text.setCharacterSize(charSize);

	MiddlePosX = position.x + x;
	
	Text.setPosition(MiddlePosX - Text.getGlobalBounds().width / 2.f , position.y - Text.getGlobalBounds().height - size.y/2.f - charSize/2.f);
	Value = Text;
	Value.setString("0");
	Value.setPosition(Value.getPosition().x, 15 + position.y - Value.getGlobalBounds().height + size.y);
	setValue(0);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ChangeButton::setText(std::string s)
{
	Text.setString(s);

	Text.setPosition(MiddlePosX - Text.getGlobalBounds().width / 2.f, Text.getPosition().y);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ChangeButton::setValue(int v)
{
	Value.setString(std::to_string(v));

	Value.setPosition(MiddlePosX - Value.getGlobalBounds().width / 2.f, Value.getPosition().y);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ChangeButton::setValue(std::string s)
{
	Value.setString(s);

	Value.setPosition(MiddlePosX - Value.getGlobalBounds().width / 2.f, Value.getPosition().y);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ChangeButton::Draw(sf::RenderWindow & m_window)
{
	Left->Draw(m_window);
	Right->Draw(m_window);

	m_window.draw(Text);
	m_window.draw(Value);
}
