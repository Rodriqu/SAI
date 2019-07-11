#include "NeuralMenu.h"

#define CHAR_SIZE 16
#define SIZE sf::Vector2f(175, 25)

//-------------------------------------------------------------------------------------------------------------------------------------------

void NeuralMenu::Buttons::CreateButtons(sf::Font & font, std::vector <std::vector <std::string> > tab)
{
	for (int i = 0; i < tab[0].size(); i++)
		InputClick.push_back(ClickButton(font, CHAR_SIZE, tab[0][i], sf::Vector2f(90, 85 + 50 * i), SIZE));
	for (int i = 0; i < tab[1].size(); i++)
	{
		InputChange.push_back(ChangeButton(font, CHAR_SIZE, "-", "+", sf::Vector2f(350, 100 + 70 * i), SIZE));
		InputChange[i].setText(tab[1][i]);
	}
	for (int i = 0; i < tab[2].size(); i++)
		WeightsClick.push_back(ClickButton(font, CHAR_SIZE, tab[2][i], sf::Vector2f(40, 285 + 50 * i), SIZE));
	for (int i = 0; i < tab[3].size(); i++)
	{
		if (i == 0)
		{
			Layers.push_back(ChangeButton(font, CHAR_SIZE, "Prev", "Next", sf::Vector2f(300, 350 + 70 * i), SIZE));
			Layers[i].setValue(1);
		}
		else if (i == 1)
			Layers.push_back(ChangeButton(font, CHAR_SIZE, "-", "+", sf::Vector2f(300, 350 + 70 * i), SIZE));
		Layers[i].setText(tab[3][i]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------
	
void NeuralMenu::Buttons::Draw(sf::RenderWindow & m_window)
{
	for (int i = 0; i < InputClick.size(); i++)
		InputClick[i].Draw(m_window);
	for (int i = 0; i < InputChange.size(); i++)
		InputChange[i].Draw(m_window);
	for (int i = 0; i < WeightsClick.size(); i++)
		WeightsClick[i].Draw(m_window);
	for (int i = 0; i < Layers.size(); i++)
		Layers[i].Draw(m_window);
}