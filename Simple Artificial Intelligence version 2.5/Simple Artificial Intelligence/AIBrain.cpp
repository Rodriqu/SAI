#include "AIBrain.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

AIBrain::AIBrain(BrainSettings & bSettings)
{
	WeightsSize = 0;

	NodesSize = bSettings.Input.size();
	if (bSettings.InputFreeNeuron) NodesSize++;

	FirstLayer = NodesSize;

	int a = 0;

	if (bSettings.GlobalFreeNeuron)
	{
		a = 1;
		NodesSize++;
		WeightsSize++;
	}

	for (int i = 0; i < bSettings.HiddenNeurons.size(); i++)
	{
		NodesSize += bSettings.HiddenNeurons[i];

		if (i == 0)
		{
			WeightsSize += bSettings.HiddenNeurons[i] * FirstLayer;
		}
		else
		{
			WeightsSize += bSettings.HiddenNeurons[i] * bSettings.HiddenNeurons[i - 1];
		}
	}

	NodesSize++;

	if (bSettings.HiddenNeurons.size() > 0)
	{
		WeightsSize += bSettings.HiddenNeurons[bSettings.HiddenNeurons.size() - 1];
	}
	else
		WeightsSize += FirstLayer;

	Weights = new float[WeightsSize];

	for (int i = 0; i < WeightsSize; i++)
		Weights[i] = 0.f;
	

	Nodes.NewNodes(FirstLayer);

	int iterator = FirstLayer;

	float *w = Weights;
	for (int i = 0; i < bSettings.HiddenNeurons.size(); i++)
	{
		if (i == 0)
		{
			for (int j = 0; j < bSettings.HiddenNeurons[i]; j++)
			{
				Nodes.NewNode(FirstLayer, w, 0);
				iterator++;

				for (int k = 0; k < FirstLayer; k++)
					w++;
			}
		}
		else
		{
			for (int j = 0; j < bSettings.HiddenNeurons[i]; j++)
			{
				int iteratorK = FirstLayer;
				for (int k = 0; k < i - 1; k++)
					iteratorK += bSettings.HiddenNeurons[k];

				Nodes.NewNode(bSettings.HiddenNeurons[i - 1], w, iteratorK);
				iterator++;

				for (int k = 0; k < bSettings.HiddenNeurons[i - 1]; k++)
					w++;
			}
		}
	}
	
	if (a == 1) Nodes.NewNode();


	if (bSettings.HiddenNeurons.size() > 0)
	{
		Nodes.NewNode(bSettings.HiddenNeurons[bSettings.HiddenNeurons.size() - 1] + a, w, NodesSize- bSettings.HiddenNeurons[bSettings.HiddenNeurons.size() - 1] - 1);
	}
	else
		Nodes.NewNode(FirstLayer + a, w, 0);
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool AIBrain::UpdateAIBrain(std::vector <float> & inputs)
{
	Nodes.setValueFromFirst(inputs);

	Nodes.UpdateFrom(FirstLayer);

	if (Nodes.getValueFromLast() > 0.f) return true;
	return false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

const std::vector <float> AIBrain::getWeights()
{
	std::vector <float> temp;
	for (int i = 0; i < WeightsSize; i++)
	{
		temp.push_back(Weights[i]);
	}
	return temp;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float AIBrain::getWeight(int i)
{
	return Weights[i];
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIBrain::setWeight(int i, float value)
{
	Weights[i] = value;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIBrain::Random()
{
	for (int i = 0; i < WeightsSize; i++)
	{
		int n;
		if (rand() % 2 == 0) n = -1;
		else n = 1;

		Weights[i] = (float)(n *  (rand() % 1001 / 1000.f));
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

AIBrain::~AIBrain()
{
	delete[] Weights; 
}