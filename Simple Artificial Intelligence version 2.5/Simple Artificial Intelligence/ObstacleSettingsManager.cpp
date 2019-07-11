#include "ObstacleSettingsManager.h"
#include "ObstacleFileNames.h"
#include <fstream>
#include <string>

//-------------------------------------------------------------------------------------------------------------------------------------------
//TODO: skomentowac

bool ObstacleSettingsManager::LoadLastUsed()
{
	using namespace std;

	fstream file;
	file.open(LAST_USED, ios::in);
	if (!file.is_open()) return false;

	string Name;
	file >> Name;
	if (Name == "") return false;

	file.close();
	file.open(Name, ios::in);
	if (!file.is_open()) return false;

	for (int i = 0; i < VARIANTS; i++)
	{
		file >> Settings.Min_DistanceToObstacle[i];
		file >> Settings.Max_DistanceToObstacle[i];
		file >> Settings.Min_Height[i];
		file >> Settings.Max_Height[i];
		file >> Settings.Min_Width[i];
		file >> Settings.Max_Width[i];
		file >> Settings.Min_DistanceToGround[i];
		file >> Settings.Max_DistanceToGround[i];
		file >> Settings.Min_SlightlyFloatingDistance[i];
		file >> Settings.Max_SlightlyFloatingDistance[i];
		file >> Settings.ChanceFloating[i];
		file >> Settings.ChanceSlightlyFloating[i];
	}

	file >> Settings.ChanceForFirstVariant;

	file.close();

	return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

bool ObstacleSettingsManager::LoadFromFile(std::string filename)
{
	using namespace std;

	fstream file;
	file.open(filename, ios::in);
	if (!file.is_open()) return false;

	for (int i = 0; i < VARIANTS; i++)
	{
		file >> Settings.Min_DistanceToObstacle[i];
		file >> Settings.Max_DistanceToObstacle[i];
		file >> Settings.Min_Height[i];
		file >> Settings.Max_Height[i];
		file >> Settings.Min_Width[i];
		file >> Settings.Max_Width[i];
		file >> Settings.Min_DistanceToGround[i];
		file >> Settings.Max_DistanceToGround[i];
		file >> Settings.Min_SlightlyFloatingDistance[i];
		file >> Settings.Max_SlightlyFloatingDistance[i];
		file >> Settings.ChanceFloating[i];
		file >> Settings.ChanceSlightlyFloating[i];
	}

	file >> Settings.ChanceForFirstVariant;

	file.close();

	return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleSettingsManager::setLastUsed(std::string filename)
{
	using namespace std;

	fstream file;
	file.open(LAST_USED, ios::out);
	
	file << filename;

	file.close();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleSettingsManager::SaveToFile(std::string filename)
{
	using namespace std;

	fstream file;
	file.open(filename, ios::out);
	
	for (int i = 0; i < VARIANTS; i++)
	{
		file << Settings.Min_DistanceToObstacle[i] << endl;
		file << Settings.Max_DistanceToObstacle[i] << endl;
		file << Settings.Min_Height[i] << endl;
		file << Settings.Max_Height[i] << endl;
		file << Settings.Min_Width[i] << endl;
		file << Settings.Max_Width[i] << endl;
		file << Settings.Min_DistanceToGround[i] << endl;
		file << Settings.Max_DistanceToGround[i] << endl;
		file << Settings.Min_SlightlyFloatingDistance[i] << endl;
		file << Settings.Max_SlightlyFloatingDistance[i] << endl;
		file << Settings.ChanceFloating[i] << endl;
		file << Settings.ChanceSlightlyFloating[i] << endl;
	}

	file << Settings.ChanceForFirstVariant << endl;

	file.close();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleSettingsManager::SaveAsNewFile()
{
	using namespace std;

	fstream file;

	std::string filename;
	
	for (int i = 1; i < 257; i++)
	{
		filename = std::string(CUSTOM_NAME) + std::to_string(i) + std::string(EXTENSION_CUSTOM);
		file.open(filename, ios::in);
		if (!file.is_open())
		{
			file.close();
			SaveToFile(filename);
			break;
		}
		file.close();
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

int ObstacleSettingsManager::getSetting(int index)
{
	if (index == 24) return Settings.ChanceForFirstVariant;

	int i = 0;
	if (index >= 12) i = 1;


	switch (index - 12*i)
	{
	case 0:	return Settings.Min_DistanceToObstacle[i];
	
	case 1:	return Settings.Max_DistanceToObstacle[i];
		
	case 2: return Settings.Min_Height[i];

	case 3: return Settings.Max_Height[i];

	case 4: return Settings.Min_Width[i];

	case 5: return Settings.Max_Width[i];

	case 6: return Settings.Min_DistanceToGround[i];

	case 7: return Settings.Max_DistanceToGround[i];

	case 8: return Settings.Min_SlightlyFloatingDistance[i];

	case 9: return Settings.Max_SlightlyFloatingDistance[i];

	case 10: return Settings.ChanceFloating[i];

	case 11: return Settings.ChanceSlightlyFloating[i];
	}
	
	return 0;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleSettingsManager::UpdateSetting(int index, int s)
{
	if (index == 24) Settings.ChanceForFirstVariant = s;

	int i = 0;
	if (index >= 12) i = 1;

	switch (index - 12*i)
	{
	case 0:	Settings.Min_DistanceToObstacle[i] = s;
		break;

	case 1:	Settings.Max_DistanceToObstacle[i] = s;
		break;

	case 2: Settings.Min_Height[i] = s;
		break;

	case 3: Settings.Max_Height[i] = s;
		break;

	case 4: Settings.Min_Width[i] = s;
		break;

	case 5: Settings.Max_Width[i] = s;
		break;

	case 6: Settings.Min_DistanceToGround[i] = s;
		break;

	case 7: Settings.Max_DistanceToGround[i] = s;
		break;

	case 8: Settings.Min_SlightlyFloatingDistance[i] = s;
		break;

	case 9: Settings.Max_SlightlyFloatingDistance[i] = s;
		break;

	case 10: Settings.ChanceFloating[i] = s;
		break;

	case 11: Settings.ChanceSlightlyFloating[i] = s;
		break;
	}
}