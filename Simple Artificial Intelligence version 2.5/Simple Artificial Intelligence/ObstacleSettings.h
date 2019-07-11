#pragma once

#define VARIANTS 2

struct ObstacleSettings
{
	int Min_DistanceToObstacle[VARIANTS] = { 200, 700 };
	int Max_DistanceToObstacle[VARIANTS] = { 350, 1000 };

	int Min_Height[VARIANTS] = { 30, 500 };
	int Max_Height[VARIANTS] = { 175, 600 };

	int Min_Width[VARIANTS] = { 20, 30 };
	int Max_Width[VARIANTS] = { 100, 100 };

	int Min_DistanceToGround[VARIANTS] = { 60, 10 };
	int Max_DistanceToGround[VARIANTS] = { 125, 50 };

	int Min_SlightlyFloatingDistance[VARIANTS] = { 25, 50 };
	int Max_SlightlyFloatingDistance[VARIANTS] = { 60, 50 };

	int ChanceFloating[VARIANTS] = { 25, 0 };
	int ChanceSlightlyFloating[VARIANTS] = { 15, 100 };

	int ChanceForFirstVariant = 90;
};