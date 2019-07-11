#include "AI.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

AI::AI(float posY, BrainSettings & bSettings) : WasDoubleJump(false), WasThirdJump(false), VerticalVelocity(0), PositionY(posY), Fitness(0), AIBrain(bSettings)
{
	IsAlive = true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AI::Update(float y, float height)
{
	PositionY += y;

	if (PositionY + height >= 720.f)
	{
		VerticalVelocity = 0;
		WasDoubleJump = WasThirdJump = false;
		PositionY = 720.f - height;
	}

}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool AI::Output(const std::vector <ENUM::InputAI> & input)
{
	std::vector <float> updatedInput;
	for (int i = 0; i < input.size(); i++)
	{
		if (input[i].Type == ENUM::POSITION_Y) updatedInput.push_back(-PositionY / 720.f + input[i].Value);
		else if (input[i].Type == ENUM::VERTICAL_VELOCITY) updatedInput.push_back(VerticalVelocity + input[i].Value);
		else if (input[i].Type == ENUM::WAS_DB_JUMP) updatedInput.push_back(input[i].Value);
		else updatedInput.push_back(input[i].Value);
	}

	if (UpdateAIBrain(updatedInput))
	{
		return checkJumps();
	}
	return false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AI::Restart(float height)
{
	PositionY = 720 - height;
	VerticalVelocity = 0;

	WasDoubleJump = WasThirdJump = false;

	IsAlive = true;

	Fitness = 0;
}
//-------------------------------------------------------------------------------------------------------------------------------------------

float AI::getVerticalVelocity()
{
	return VerticalVelocity;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AI::setVerticalVelocity(float velocity)
{
	VerticalVelocity = velocity;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float AI::getFitness()
{
	return Fitness;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void AI::setFitness(float fit)
{
	Fitness = fit;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float AI::getPositionY()
{
	return PositionY;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool AI::checkJumps()
{
	if (WasDoubleJump)
		if (WasThirdJump) return false;
		else
		{
			WasThirdJump = true;
			return true;
		}
	else
	{
		WasDoubleJump = true;
		return true;
	}
}




	



