#include "NeuralMenu.h"
#include "AI.h"

#define MAX_VISION 5

//-------------------------------------------------------------------------------------------------------------------------------------------

NeuralMenu::NeuralMenu(sf::Font & font) : BrainDisplay(font)
{
	std::vector <std::vector <std::string> > tab = {
		{ "Position Y", "Was Double Jump", "Vertical Velocity" },
		{ "Obstacle Height: ", "Obstacle Distance: ", "Obstacle m to Ground: " },
		{ "Random Weights", "Input Free Nueron", "Global Free Neuron" },
		{ "Hidden Layer", "Neurons: " }
	};

	Button.CreateButtons(font, tab);

	for (int i = 0; i < Button.WeightsClick.size(); i++)
		Button.WeightsClick[0].setActive(false);

	CanStart = 0;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NeuralMenu::Update(sf::Vector2i mousePosition, bool mouseLeft)
{
	for (int i = 0; i < Button.InputClick.size(); i++)
	{
		if (Button.InputClick[i].CheckBounds(mousePosition))
		{
			if (mouseLeft)
			{
				if (Button.InputClick[i].IsActive())
				{
					Inputs.Quantity[i] = 0;
					Button.InputClick[i].setActive(false);
					CanStart--;
				}
				else
				{
					Inputs.Quantity[i] = 1;
					Button.InputClick[i].setActive(true);
					CanStart++;
				}
			}
		}
	}

	for (int i = 0; i < Button.InputChange.size(); i++)
	{
		if (Button.InputChange[i].CheckBoundsLeft(mousePosition))
		{
			if (mouseLeft)
			{
				if (Inputs.Quantity[i + 3] > 0)
				{
					Inputs.Quantity[i + 3]--;
					CanStart--;
					Button.InputChange[i].setValue(Inputs.Quantity[i + 3]);
				}
			}
		}
		if (Button.InputChange[i].CheckBoundsRight(mousePosition))
		{
			if (mouseLeft)
			{
				if (Inputs.Quantity[i + 3] < MAX_VISION)
				{
					Inputs.Quantity[i + 3]++;
					CanStart++;
					Button.InputChange[i].setValue(Inputs.Quantity[i + 3]);
				}
			}
		}
	}

	for (int i = 0; i < Button.WeightsClick.size(); i++)
	{
		if (Button.WeightsClick[i].CheckBounds(mousePosition))
		{
			if (mouseLeft)
			{
				Button.WeightsClick[i].setActive(!Button.WeightsClick[i].IsActive());
			}
		}
	}

	for (int i = 0; i < Button.Layers.size(); i++)
	{
		if (Button.Layers[i].CheckBoundsLeft(mousePosition))
		{
			if (mouseLeft)
			{
				if (i == 0)
				{
					if (Layer > 1) Layer--;
					Button.Layers[i].setValue(Layer);
					Button.Layers[i + 1].setValue(Neurons[Layer - 1]);
				}
				else if (i == 1)
				{
					if (Neurons[Layer - 1] > 1) Neurons[Layer - 1]--;
					else if (Neurons[Layer - 1] == 1)
					{
						if (Layer != MAX_LAYERS)
						{
							if (Neurons[Layer] == 0) Neurons[Layer - 1]--;
						}
						else Neurons[Layer - 1]--;
					}

					Button.Layers[i].setValue(Neurons[Layer - 1]);
				}
			}
		}

		if (Button.Layers[i].CheckBoundsRight(mousePosition))
		{
			if (mouseLeft)
			{
				if (i == 0)
				{
					if (MAX_LAYERS > Layer)
						if (Neurons[Layer - 1] > 0) Layer++;
					Button.Layers[i].setValue(Layer);
					Button.Layers[i + 1].setValue(Neurons[Layer - 1]);
				}
				else if (i == 1)
				{
					if (Neurons[Layer - 1] < MAX_NEURONS) Neurons[Layer - 1]++;
					Button.Layers[i].setValue(Neurons[Layer - 1]);
				}
			}
		}
	}

	if (CanStart > 0)
	{
		BrainSettings temp = getBrainSettings();
		AI ai(50, temp);
		BrainDisplay.ChangeNames(Names);
		BrainDisplay.Initialize(temp);
		BrainDisplay.Update(ai.getWeights());
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

BrainSettings NeuralMenu::getBrainSettings()
{
	BrainSettings tempSettings;
	std::vector <std::string> tempNames;

	for (int i = 0; i < Inputs.Size; i++)
	{
		if (Inputs.Quantity[i] > 0)
		{
			ENUM::InputAI temp;

			if (i < 3)
			{
				temp.Type = static_cast<ENUM::InputAIType> (i);
				tempNames.push_back(Inputs.Name[i]);
				tempSettings.Input.push_back(temp);
			}
			else if (i < 6)
			{
				for (int j = 1; j <= Inputs.Quantity[i]; j++)
				{
					temp.Type = static_cast<ENUM::InputAIType> (i);
					tempNames.push_back(std::to_string(j) + Inputs.Name[i]);
					tempSettings.Input.push_back(temp);
				}
			}
		}
	}

	tempSettings.RandomWeights = Button.WeightsClick[0].IsActive();
	tempSettings.InputFreeNeuron = Button.WeightsClick[1].IsActive();
	tempSettings.GlobalFreeNeuron = Button.WeightsClick[2].IsActive();

	for (int i = 0; i < MAX_LAYERS; i++)
		if (Neurons[i] != 0)
			tempSettings.HiddenNeurons.push_back(Neurons[i]);
		else break;

		if (tempSettings.InputFreeNeuron) tempNames.push_back("Free");
		if (tempSettings.GlobalFreeNeuron) tempNames.push_back("Global"); /////// tu moze byc bug bo names sa wczesniej zwracana a tu ustawiane

		Names = tempNames;

		return tempSettings;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NeuralMenu::Draw(sf::RenderWindow & m_window)
{
	if (CanStart) BrainDisplay.Draw(m_window);

	Button.Draw(m_window);
}
