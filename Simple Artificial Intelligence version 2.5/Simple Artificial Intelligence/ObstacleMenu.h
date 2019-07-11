#pragma once
#include "Buttons.h"
#include "ObstacleSettingsManager.h"


class ObstacleMenu
{
private:
	ObstacleSettingsManager FM;
	
	std::vector <ChangeButton> Buttons;

	ChangeButton VariantButton;
	ChangeButton VariantChanceButton;

	ClickButton LoadDefault;
	ClickButton LoadLast;
	ClickButton LoadPreset;
	ClickButton LoadCustom;
	ClickButton SaveAs;
	ClickButton OK;
	ClickButton New;

	ChangeButton ChooseFile;

	bool ShowChooseFile;

	std::vector <std::string> Filenames;

	int FilenameIterator;

	void Load();
	void setFilenames(std::string ext);
	void SetButtonsInActive(bool isSaving);
	void UpdateButtonsValues();
protected:
	void Update(sf::Vector2i mousePosition, bool mouseLeft);

	void Draw(sf::RenderWindow & m_window);

	void setLastUsed();

public:
	ObstacleMenu(sf::Font & font);

	ObstacleSettings getObstacleSettings() { return FM.getSettings(); }
};