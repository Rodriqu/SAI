#pragma once
#include "Level.h"
#include <fstream>

Level * LoadLevelFromFile(const char *ptr)
{
	std::fstream file;
	file.open(ptr, std::ios::in);
	if (file.is_open())
	{
		float data[3];
		for (int i = 0; i < 3; i++)
		{
			if (!(file >> data[i]))
				if (i == 0) return new Level();
				else if (i == 1) return new Level(data[0]);
				else if (i == 2) return new Level(data[0], data[1]);
		}
		return new Level(data[0], data[1], data[2]);
	}
	else
		return new Level();
}