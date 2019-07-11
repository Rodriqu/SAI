#include "AIsDisplay.h"
#include "AIsColors.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

AIsDisplay::AIsDisplay(sf::Font & font, sf::Vector2f size, float posX, int generation) : Generation(generation)
{
	Text.setFont(font);
	Text.setCharacterSize(20);
	Text.setFillColor(sf::Color::Black);

	RectShape.setFillColor(NORMAL_FILL_COLOR);
	RectShape.setOutlineThickness(1);
	RectShape.setOutlineColor(OUTLINE_COLOR);
	RectShape.setSize(size);
	RectShape.setPosition(posX, 0);

	Average = 0.f;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsDisplay::Update(bool isNextGeneration, const std::vector <float> & posY, int score)
{	
	PositionY = posY;

	if (isNextGeneration)
	{
		Generation++;
		setAverage(score);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsDisplay::Draw(sf::RenderWindow & m_window)
{
	DrawText(m_window);

	for (int i = PositionY.size() - 1; i > 0; i--)
	{
		RectShape.setPosition(RectShape.getPosition().x, PositionY[i]);
		m_window.draw(RectShape);
	}


	if (PositionY.size() > 0)
	{
		RectShape.setFillColor(CHOSEN_FILL_COLOR);
		RectShape.setPosition(RectShape.getPosition().x, PositionY[0]);
		m_window.draw(RectShape);
	}

	RectShape.setFillColor(NORMAL_FILL_COLOR);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsDisplay::DrawText(sf::RenderWindow & m_window)
{
	Text.setPosition(500, 0);
	Text.setString("GEN " + std::to_string(Generation));
	m_window.draw(Text);

	Text.setPosition(700, 0);
	Text.setString("AVERAGE " + std::to_string(Average).substr(0,4));
	m_window.draw(Text);

	float sum = 0;
	for (int i = 0; i < A_SIZE; i++)
	{
		sum += AverageSIZE[i];
	}

	Text.setPosition(850, 0);
	Text.setString(std::to_string(sum/((float)A_SIZE)).substr(0, 4));
	//m_window.draw(Text);
	//TODO: AVERAGE OF TEN

	Text.setPosition(300, 0);
	Text.setString("ALIVE " + std::to_string(PositionY.size()));
	m_window.draw(Text);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsDisplay::setAverage(int score)
{
	Average = ((float)(Average * (Generation - 1)) + (float)score) / (float)Generation;

	for (int i = A_SIZE -1; i > 0; i--)
	{
		AverageSIZE[i - 1] = AverageSIZE[i];
	}

	AverageSIZE[A_SIZE - 1] = score;
}