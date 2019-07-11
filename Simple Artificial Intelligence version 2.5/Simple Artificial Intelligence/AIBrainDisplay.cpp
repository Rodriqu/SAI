#include "AIBrainDisplay.h"

#define NODE_COLOR sf::Color::Black
#define NODE_OUTLINE_COLOR sf::Color::Black
#define NODE_INPUT_COLOR sf::Color::Green
#define NODE_OUTPUT_COLOR sf::Color::Red
#define NODE_GLOBAL_FREE_COLOR sf::Color::Blue
#define NODE_INPUT_FREE_COLOR sf::Color::Cyan
#define NODE_DISTANCE 100

AIBrainDisplay::AIBrainDisplay(sf::Font & font, const std::vector <std::string> & inputName, const BrainSettings & bSettings)
{
	Text.setFont(font);
	Text.setCharacterSize(15);
	Text.setFillColor(sf::Color::Red);
	Text.setOrigin(0, 7.5);

	Node.setSize(sf::Vector2f(NodeSize, NodeSize));

	Node.setFillColor(NODE_COLOR);
	Node.setOutlineThickness(1);
	Node.setOutlineColor(NODE_OUTLINE_COLOR);

	Node.setOrigin(NodeSize / 2, NodeSize / 2);

	Initialize(bSettings);

	InputName = inputName;
}

AIBrainDisplay::AIBrainDisplay(sf::Font & font, const std::vector <std::string> & inputName) : InputName(inputName)
{
	Text.setFont(font);
	Text.setCharacterSize(15);
	Text.setFillColor(sf::Color::Red);
	Text.setOrigin(0, 7.5);

	Node.setSize(sf::Vector2f(NodeSize, NodeSize));

	Node.setFillColor(NODE_COLOR);
	Node.setOutlineThickness(1);
	Node.setOutlineColor(NODE_OUTLINE_COLOR);

	Node.setOrigin(NodeSize / 2, NodeSize / 2);

	InputName = inputName;
}

AIBrainDisplay::AIBrainDisplay(sf::Font & font)
{
	Text.setFont(font);
	Text.setCharacterSize(15);
	Text.setFillColor(sf::Color::Red);
	Text.setOrigin(0, 7.5);

	Node.setSize(sf::Vector2f(NodeSize, NodeSize));

	Node.setFillColor(NODE_COLOR);
	Node.setOutlineThickness(1);
	Node.setOutlineColor(NODE_OUTLINE_COLOR);

	Node.setOrigin(NodeSize / 2, NodeSize / 2);
}

void AIBrainDisplay::Update(const std::vector <float> weights, const std::vector <int> & weightQuantity)
{
	Weights = weights;
	WeightQuantity = weightQuantity;
}

void AIBrainDisplay::Update(const std::vector <float> weights)
{
	Weights = weights;
	WeightQuantity = std::vector <int>(Weights.size(), 0);
}
/*
void AIBrainDisplay::Draw(sf::RenderWindow & m_window)
{
	sf::VertexArray line(sf::Lines, 2);

	line[1].position = sf::Vector2f(1200, 250);

	for (int i = 0; i < Weights.size(); i++)
	{
		line[0].color = sf::Color(125 + 125 * Weights[i], 0, 0);
		line[1].color = sf::Color(125 + 125 * Weights[i], 0, 0);

		line[0].position = sf::Vector2f(800, 50 + 50 * i);

		Text.setPosition(600, 40 + 50 * i);
		
		if (WeightQuantity[i] == 0)
		{
			if (InputName.size() > i)
				Text.setString(InputName[i]);
			else
				Text.setString("Hidden");
		}
		else
		{
			if (InputName.size() > i)
				Text.setString(std::to_string(WeightQuantity[i]) + "  " + InputName[i] + " " + std::to_string(Weights[i]));
			else
				Text.setString(std::to_string(WeightQuantity[i]) + "  " + std::to_string(Weights[i]));
		}

		if (Weights[i] != 0 || WeightQuantity[i] == 0)
		{
			m_window.draw(Text);
			m_window.draw(line);
		}
	}
}
*/

void AIBrainDisplay::Initialize(const BrainSettings & bSettings)
{
	NodePositions.clear();
	int a = bSettings.Input.size() + bSettings.InputFreeNeuron;

	std::vector <float> temp;

	for (int i = 0; i < a; i++)
		temp.push_back((500 / (a + 1))*(i + 1));

	NodePositions.push_back(temp);

	for (int i = 0; i < bSettings.HiddenNeurons.size(); i++)
	{
		std::vector <float> temp;
		for(int j = 0; j < bSettings.HiddenNeurons[i]; j++)
			temp.push_back((500 / (bSettings.HiddenNeurons[i] + 1))*(j + 1));

		NodePositions.push_back(temp);
	}

	temp.clear();
	temp.push_back(250.f);

	NodePositions.push_back(temp);

	PositionX = 1260 - NodePositions.size() * (NODE_DISTANCE + NodeSize);

	GlobalFree = bSettings.GlobalFreeNeuron;
	InputFree = bSettings.InputFreeNeuron;
}


void AIBrainDisplay::Draw(sf::RenderWindow & m_window)
{
	sf::VertexArray line(sf::Lines, 2);
	
	if (NodePositions.size() == 1) return;

	Node.setFillColor(NODE_INPUT_COLOR);

	for (int i = 0; i < NodePositions[0].size(); i++)
	{
		Node.setPosition(PositionX + NODE_DISTANCE, NodePositions[0][i]);
		if(InputName.size() > i) Text.setString(InputName[i]);
		Text.setPosition(PositionX + NODE_DISTANCE - 100, NodePositions[0][i]);

		if (i == NodePositions[0].size() - 1) if(InputFree) Node.setFillColor(NODE_INPUT_FREE_COLOR);
			
		m_window.draw(Node);
		m_window.draw(Text);
	}
	Node.setFillColor(NODE_COLOR);

	int j = 1;
	int k = 0;
	int r = 1;
	bool displayed = false;

	if(NodePositions.size() == 2) Node.setFillColor(NODE_OUTPUT_COLOR);
	Node.setPosition(PositionX + 2*NODE_DISTANCE + NodeSize, NodePositions[1][0]);
	line[1].position = Node.getPosition();


	for (int i = 0; i < Weights.size(); i++)
	{
		
		if (k >= NodePositions[j - 1].size())
		{
			if (r >= NodePositions[j].size())
			{
				j++;
				r = 0;
			}

			if (i == Weights.size() - 1 && GlobalFree)
			{
				Node.setFillColor(NODE_GLOBAL_FREE_COLOR);
				//Node.setPosition(PositionX - NODE_DISTANCE/2 + (NODE_DISTANCE + NodeSize) * j, 300);  
				Node.setPosition(PositionX + NODE_DISTANCE - 10 + (NODE_DISTANCE + NodeSize) * (j-1), 320);   // POSITION OF GLOBAL FREE NUERON
			}
			else
			{
				if (j == NodePositions.size() - 1) Node.setFillColor(NODE_OUTPUT_COLOR);
				Node.setPosition(PositionX + NODE_DISTANCE + (NODE_DISTANCE + NodeSize) * j, NodePositions[j][r]);
				r++;
			}

			k = 0;
			line[1].position = Node.getPosition();
			displayed = false;
		}

		line[0].color = sf::Color(125 + 125 * Weights[i], 0, 0);
		line[1].color = sf::Color(125 + 125 * Weights[i], 0, 0);

		line[0].position = sf::Vector2f(PositionX + NODE_DISTANCE + (NODE_DISTANCE + NodeSize) * (j - 1), NodePositions[j - 1][k]);

		k++;
		
		if (Weights[i] != 0 || WeightQuantity[i] == 0)
		{
			m_window.draw(line);
			if (!displayed) 
			{
				m_window.draw(Node);
				displayed = true;
				Node.setFillColor(NODE_COLOR);
			}
		}
	}
}

void AIBrainDisplay::ChangeNames(const std::vector <std::string> & inputNames)
{
	InputName = inputNames;
}