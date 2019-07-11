#pragma once
#include <SFML\Graphics.hpp>
#include "AIBrain.h"
#include "BrainSettings.h"


class AI : public AIBrain
{
private:
	bool WasDoubleJump;
	bool WasThirdJump;
	bool IsAlive;
	float Fitness;
	float VerticalVelocity;
	float PositionY;

	bool checkJumps();

public:
	AI(float posY, BrainSettings & bSettings);

	void Update(float y, float width);
	bool Output(const std::vector <ENUM::InputAI> & input);


	void Restart(float height);

	float getVerticalVelocity();
	void setVerticalVelocity(float v);

	float getFitness();
	void setFitness(float fit);

	float getPositionY();

	bool getIsAlive() { return IsAlive; }
	void setIsAlive(bool isA) { IsAlive = isA; }
};