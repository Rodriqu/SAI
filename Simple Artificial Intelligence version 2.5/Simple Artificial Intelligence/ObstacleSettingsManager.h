#pragma once
#include "ObstacleSettings.h"
#include <string>

class ObstacleSettingsManager
{
private:
	ObstacleSettings Settings;
public:
	bool LoadLastUsed();
	bool LoadFromFile(std::string filename);

	void setLastUsed(std::string filename);

	void SaveToFile(std::string filename);
	void SaveAsNewFile();

	ObstacleSettings getSettings() { return Settings; }
	void UpdateSettings(ObstacleSettings s) { Settings = s; }

	int getSetting(int index);
	void UpdateSetting(int index, int s);
};