#include "AIsControl.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

AIsControl::AIsControl(sf::Vector2f size, float posX, int populationSize, BrainSettings & bSettings) : Input(bSettings.Input)
{
	float posY = 720 - size.y;

	
	for (int i = 0; i < populationSize; i++)
	{
		AIs.push_back(new AI(posY, bSettings));
	}

	if (bSettings.RandomWeights)
		for (int i = 0; i < AIs.size(); i++)
			AIs[i]->Random();

	Shape.width = size.x;
	Shape.height = size.y;
	Shape.left = posX;
	Shape.top = posY;

	WeightsSize = AIs[0]->getWeights().size();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsControl::InputUpdate(const ObstacleControl & obstacle)
{
	int j[3] = { 0,0,0 };

	for (int i = 0; i < Input.size(); i++)
	{
		if (Input[i].Type == ENUM::OB_LEFT)
		{
			j[0]++;
			Input[i].Value = (1280.f - obstacle.getNthToX(Shape.left, j[0]).left + Shape.left + Shape.width) / 1280.f;
		}
		else if (Input[i].Type == ENUM::OB_HEIGHT)
		{
			j[1]++;
			Input[i].Value = obstacle.getNthToX(Shape.left, j[1]).height / 720.f;
		}
		else if (Input[i].Type == ENUM::OB_TOP_HEIGHT)
		{
			j[2]++;
			Input[i].Value = (720.f - obstacle.getNthToX(Shape.left, j[2]).top - obstacle.getNthToX(Shape.left, j[2]).height) / 720.f;
		}
		else if (Input[i].Type == ENUM::POSITION_Y) Input[i].Value = (720.f - Shape.width) / 720.f;
		else Input[i].Value = 0;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool AIsControl::Update(const ObstacleControl & obstacle, float time, float gravity, float score)
{
	int Alive = 0;

	InputUpdate(obstacle);

	for (int i = 0; i < AIs.size(); i++)
	{
		if (AIs[i]->getIsAlive())
		{
			Alive++;

			float distanceY = (-AIs[i]->getVerticalVelocity() * time) + (gravity*time*time / 2.f);

			AIs[i]->Update(distanceY, Shape.height);

			if(AIs[i]->Output(Input)) AIs[i]->setVerticalVelocity(75.f);
			else AIs[i]->setVerticalVelocity(AIs[i]->getVerticalVelocity() - gravity*time);

			Shape.top = AIs[i]->getPositionY();
			if (Shape.intersects(obstacle.getNthToX(Shape.left, 1)))
			{
				AIs[i]->setIsAlive(false);
				AIs[i]->setFitness(score);
			}
		}
	}

	if (Alive == 0)
	{
		NextGen();
		return true;
	}

	return false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsControl::NextGen()
{
	Sort();
	Mutate();

	for (int i = 0; i < AIs.size(); i++)
	{
		AIs[i]->Restart(Shape.height);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsControl::Sort()
{
	for (int i = 0; i < AIs.size(); i++)
		for (int j = 0; j < AIs.size() - 1; j++)
			if (AIs[j]->getFitness() < AIs[j + 1]->getFitness())
			{
				AI *Temp = AIs[j];
				AIs[j] = AIs[j + 1];
				AIs[j + 1] = Temp;
			}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AIsControl::Mutate()
{
	std::vector<AI*> temp;

	int size = AIs.size() / 8;
	for (int i = 0; i < size; i++)
	{
		temp.push_back(AIs[i]);
	}

	for (int i = 1; i < AIs.size(); i++)
	{
		int r = rand() % (size);
		int r2 = rand() % (size);

		if (rand() % 10 == 1) r = rand() % (size / 2);
		if (rand() % 5 == 1) r2 = rand() % (size / 5);

		
		

		for (int j = 0; j < WeightsSize; j++)
		{
			int a = rand() % 3;
			if (a == 1) AIs[i]->setWeight(j, temp[r]->getWeight(j));
			else if(a == 2) AIs[i]->setWeight(j, temp[r2]->getWeight(j));
		}

		if (rand() % 100 > 74)
		{
			int n;
			if (rand() % 2 == 0) n = -1;
			else n = 1;

			float m = n * (rand() % 1001) / 1000.f;
			int a = rand() % WeightsSize;
			m = AIs[i]->getWeight(a) + m;
			if (m > 1) m = 1;
			else if (m < -1) m = -1;
			else if (rand() % 20 == 0) m = 0;

			AIs[i]->setWeight(a, m);
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

std::vector <float> AIsControl::getPositionsY(int ch)
{
	std::vector <float> temp;

	if (AIs[ch]->getIsAlive()) temp.push_back(AIs[ch]->getPositionY());

	for (int i = 0; i < AIs.size(); i++)
	{
		if (AIs[i]->getIsAlive()) if(i != ch) temp.push_back(AIs[i]->getPositionY());
	}

	return temp;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

const std::vector <float> AIsControl::getChosenWeights(int ch)
{
	return AIs[ch]->getWeights();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

std::vector <int> AIsControl::getWeightsQuantity(int ch)
{
	int size = AIs[0]->getWeights().size();

	std::vector <int> temp(size, 1);

	for (int i = 1; i < AIs.size(); i++)
	{
		for (int j = 0; j < size; j++)
		{
			if (AIs[ch]->getWeight(j) == AIs[i]->getWeight(j)) temp[j]++;
		}
	}

	return temp;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

AIsControl::~AIsControl()
{
	for (int i = 0; i < AIs.size(); i++)
		delete AIs[i];
	AIs.clear();
}
