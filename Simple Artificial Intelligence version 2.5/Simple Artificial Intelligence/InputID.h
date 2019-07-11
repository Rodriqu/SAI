#pragma once
#include <string>

#define ID_SIZE 6
#define MAX_VISION 5

struct InputID
{
	const int Size = ID_SIZE;
	int Quantity[ID_SIZE] = {};
	const std::string Name[ID_SIZE] = {"Position Y", "Was DB Jump", "Velocity Y", " Height", " Distance", " Height To Ground"};
};

