#include "ObstacleMenu.h"
#include "ObstacleFileExtensions.h"
#include "SearchForFiles.h"

#define CHAR_SIZE 16
#define CHAR_SIZE_VARIANT 20
#define SIZE sf::Vector2f(175, 25)
#define SIZE_VARIANT sf::Vector2f(150, 30)

//-------------------------------------------------------------------------------------------------------------------------------------------

ObstacleMenu::ObstacleMenu(sf::Font & font) : VariantButton(font, CHAR_SIZE_VARIANT, "<",">", sf::Vector2f(100, 30), SIZE_VARIANT), 
	VariantChanceButton(font, CHAR_SIZE_VARIANT, "-", "+", sf::Vector2f(300, 30), SIZE_VARIANT),
	LoadDefault(font, CHAR_SIZE, "Load Default", sf::Vector2f(500, 20), SIZE),
	LoadLast(font, CHAR_SIZE, "Load Last Used", sf::Vector2f(700, 20), SIZE),
	LoadPreset(font, CHAR_SIZE, "Load Preset", sf::Vector2f(500, 50), SIZE),
	LoadCustom(font, CHAR_SIZE, "Load Custom", sf::Vector2f(700, 50), SIZE),
	SaveAs(font, CHAR_SIZE, "Save as", sf::Vector2f(500, 100), SIZE),
	OK(font, CHAR_SIZE, "OK", sf::Vector2f(700, 150), SIZE),
	New(font, CHAR_SIZE, "New file", sf::Vector2f(500, 150), SIZE),
	ChooseFile(font, CHAR_SIZE, "<", ">", sf::Vector2f(700,100), SIZE)
{
	std::vector <std::string> tab = {"Min Dist To Obstacle", "Max Dist To Obstacle", "Min Height", "Max Height", "Min Width", "Max Width", "Min Dist To Ground", "Max Dist To Ground", "Min Floating Distance", "Max Floating Distance", "Chance Flying", "Chance Floating"};
	sf::Vector2f pos;

	FilenameIterator = 0;

	VariantButton.setValue("A");
	VariantButton.setText("Variant");

	VariantChanceButton.setText("Variant A Chance");

	for (int k = 0; k < VARIANTS; k++)
	{
		int j = 0;
		for (int i = 0; i < 12; i++)
		{
			if (i % 2 == 0) pos = sf::Vector2f(75, 130 + 36 * i);
			else pos.x += 200;

			if (i == 6 )
			{
				pos.x -= 20;
				pos.y += 20;
			}
			else if (i == 8)
			{
				pos.x -= 20;
				pos.y += 20;
			}
			else if (i == 10)
			{
				pos.y = 366;
				pos.x = 455;
			}
			else if (i == 11)
			{
				pos.y = 438;
				pos.x = 455;
			}
			Buttons.push_back(ChangeButton(font, CHAR_SIZE, "-", "+", pos, SIZE));
			Buttons[i + 12*k].setText(tab[j]);
			j++;
		}
	}

	if (FM.LoadLastUsed())
		LoadLast.setActive(true);
	else
		LoadDefault.setActive(true);

	ShowChooseFile = false;

	UpdateButtonsValues();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleMenu::Update(sf::Vector2i mousePosition, bool mouseLeft)
{
	int k = 0;
	if (VariantButton.getValue() == "B") k = 1;

	for (int i = 12*k; i < Buttons.size() - 12*(1-k); i++)
	{
		if (i < 10 + 12*k)
		{
			if (Buttons[i].CheckBoundsRight(mousePosition))
			{
				if (mouseLeft)
				{
					int a = FM.getSetting(i);

					if (a >= 500)
						a += 100;
					else if (a >= 250)
						a += 50;
					else if (a >= 100)
						a += 25;
					else if (a >= 30)
						a += 10;
					else if (a >= 10)
						a += 5;
					else if (a >= 0)
						a += 1;

					if (i % 2 == 0)
						if (FM.getSetting(i + 1) < a)
							a = FM.getSetting(i + 1);

					FM.UpdateSetting(i, a);
					Buttons[i].setValue(a);

					SetButtonsInActive(SaveAs.IsActive());
				}
			}
			if (Buttons[i].CheckBoundsLeft(mousePosition))
			{
				if (mouseLeft)
				{
					int a = FM.getSetting(i);

					if (a > 500)
						a -= 50;
					else if (a > 250)
						a -= 50;
					else if (a > 100)
						a -= 25;
					else if (a > 30)
						a -= 10;
					else if (a > 10)
						a -= 5;
					else if (a > 0)
						a -= 1;

					if (i % 2 == 1)
						if (FM.getSetting(i - 1) > a)
							a = FM.getSetting(i - 1);

					FM.UpdateSetting(i, a);
					Buttons[i].setValue(a);

					SetButtonsInActive(SaveAs.IsActive());
				}
			}
		}
		else
		{
			if (Buttons[i].CheckBoundsRight(mousePosition))
			{
				if (mouseLeft)
				{
					int a = FM.getSetting(i);

					a += 5;

					if (a > 100)
						a = 100;

					FM.UpdateSetting(i, a);
					Buttons[i].setValue(a);

					SetButtonsInActive(SaveAs.IsActive());
				}
			}
			if (Buttons[i].CheckBoundsLeft(mousePosition))
			{
				if (mouseLeft)
				{
					int a = FM.getSetting(i);

					a -= 5;

					if (a < 0)
						a = 0;

					FM.UpdateSetting(i, a);
					Buttons[i].setValue(a);

					SetButtonsInActive(SaveAs.IsActive());
				}
			}
		}
	}

	
	if (VariantButton.CheckBoundsRight(mousePosition))
	{
		if (mouseLeft)
		{
			if (VariantButton.getValue() == "A")
				VariantButton.setValue("B");
			else
				VariantButton.setValue("A");
		}
	}
	if (VariantButton.CheckBoundsLeft(mousePosition))
	{
		if (mouseLeft)
		{
			if (VariantButton.getValue() == "A")
				VariantButton.setValue("B");
			else
				VariantButton.setValue("A");
		}
	}

	if (VariantChanceButton.CheckBoundsRight(mousePosition))
	{
		if (mouseLeft)
		{
			SetButtonsInActive(SaveAs.IsActive());

			int a = FM.getSetting(Buttons.size());

			a += 5;

			if (a > 100)
				a = 100;

			FM.UpdateSetting(Buttons.size(), a);
			VariantChanceButton.setValue(a);
		}
	}
	if (VariantChanceButton.CheckBoundsLeft(mousePosition))
	{
		if (mouseLeft)
		{
			SetButtonsInActive(SaveAs.IsActive());

			int a = FM.getSetting(Buttons.size());

			a -= 5;

			if (a < 0)
				a = 0;

			FM.UpdateSetting(Buttons.size(), a);
			VariantChanceButton.setValue(a);
		}
	}

	if (LoadDefault.CheckBounds(mousePosition))
	{
		if (mouseLeft)
		{
			if (!LoadDefault.IsActive())
			{
				SetButtonsInActive(false);

				LoadDefault.setActive(true);
				
				FM = ObstacleSettingsManager();
				UpdateButtonsValues();
			}
		}
	}

	if (LoadLast.CheckBounds(mousePosition))
	{
		if (mouseLeft)
		{
			if (!LoadLast.IsActive())
			{
				if (FM.LoadLastUsed())
				{
					SetButtonsInActive(false);

					LoadLast.setActive(true);

					UpdateButtonsValues();
				}
			}
		}
	}

	if (LoadPreset.CheckBounds(mousePosition))
	{
		if (mouseLeft)
		{
			if (!LoadPreset.IsActive())
			{
				SetButtonsInActive(false);

				LoadPreset.setActive(true);
				ShowChooseFile = true;

				setFilenames(EXTENSION_PRESET);
				UpdateButtonsValues();
			}
		}
	}

	if (LoadCustom.CheckBounds(mousePosition))
	{
		if (mouseLeft)
		{
			if (!LoadCustom.IsActive())
			{
				SetButtonsInActive(false);

				LoadCustom.setActive(true);
				ShowChooseFile = true;

				setFilenames(EXTENSION_CUSTOM);
				UpdateButtonsValues();
			}
		}
	}

	if (SaveAs.CheckBounds(mousePosition))
	{
		if (mouseLeft)
		{
			if (!SaveAs.IsActive())
			{
				SetButtonsInActive(true);

				setFilenames(EXTENSION_CUSTOM);

				if (Filenames.size() > 0)
				{
					ChooseFile.setText("Choose");
					ChooseFile.setValue(Filenames[FilenameIterator]);
				}
				else
					ChooseFile.setText("NO FILES FOUND");
			}
		}
	}

	if (SaveAs.IsActive())
	{
		if (OK.CheckBounds(mousePosition))
		{
			if (mouseLeft)
			{
				if (Filenames.size() > 0)
				{
					SetButtonsInActive(false);
					FM.SaveToFile(Filenames[FilenameIterator]);
				}
			}
		}
		if (New.CheckBounds(mousePosition))
		{
			if (mouseLeft)
			{
				SetButtonsInActive(false);
				FM.SaveAsNewFile();
			}
		}
	}

	if (ShowChooseFile)
	{
		if (ChooseFile.CheckBoundsRight(mousePosition))
		{
			if (mouseLeft)
			{
				if (Filenames.size() > 1)
				{
					FilenameIterator++;
					if (FilenameIterator >= Filenames.size())
						FilenameIterator = 0;

					if (!SaveAs.IsActive())
					{
						Load();
						UpdateButtonsValues();
					}
					else
						ChooseFile.setValue(Filenames[FilenameIterator]);
				}
			}
		}

		if (ChooseFile.CheckBoundsLeft(mousePosition))
		{
			if (mouseLeft)
			{
				if (Filenames.size() > 1)
				{
					FilenameIterator--;
					if (FilenameIterator <= -1)
						FilenameIterator = Filenames.size() - 1;
					
					if (!SaveAs.IsActive())
					{
						Load();
						UpdateButtonsValues();
					}
					else
						ChooseFile.setValue(Filenames[FilenameIterator]);
				}
			}
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleMenu::Draw(sf::RenderWindow & m_window)
{
	int k = 0;
	if (VariantButton.getValue() == "B") k = 1;

	for (int i = 12*k; i < Buttons.size() - 12*(1-k); i++)
		Buttons[i].Draw(m_window);

	VariantButton.Draw(m_window);
	VariantChanceButton.Draw(m_window);

	LoadDefault.Draw(m_window);
	LoadLast.Draw(m_window);

	LoadPreset.Draw(m_window);
	LoadCustom.Draw(m_window);

	SaveAs.Draw(m_window);

	if (ShowChooseFile)
		ChooseFile.Draw(m_window);

	if (SaveAs.IsActive())
	{
		OK.Draw(m_window);
		New.Draw(m_window);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleMenu::setLastUsed()
{
	if (LoadDefault.IsActive())
		FM.setLastUsed("");
	else if (LoadCustom.IsActive() || LoadPreset.IsActive())
		FM.setLastUsed(Filenames[FilenameIterator]);
	else if (!LoadLast.IsActive())
	{
		std::string f = "temporary.tempOB";
		FM.SaveToFile(f);
		FM.setLastUsed(f);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleMenu::Load()
{
	if (!FM.LoadFromFile(Filenames[FilenameIterator]))
	{
		ChooseFile.setText("COULDN'T LOAD");
		ChooseFile.setValue("");
	}
	else
	{
		if(!SaveAs.IsActive()) 
			ChooseFile.setText("LOADED");
		else 
			ChooseFile.setText("Choose");

		ChooseFile.setValue(Filenames[FilenameIterator]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleMenu::setFilenames(std::string ext)
{
	Filenames = SearchForFiles(ext);

	FilenameIterator = 0;

	if (Filenames.size() == 0)
	{
		ChooseFile.setText("NO FILES FOUND");
		ChooseFile.setValue("");
	}
	else if(!SaveAs.IsActive())
		Load();
}

//-------------------------------------------------------------------------------------------------------------------------------------------


void ObstacleMenu::SetButtonsInActive(bool isSaving)
{
	LoadDefault.setActive(false);
	LoadLast.setActive(false);
	LoadPreset.setActive(false);
	LoadCustom.setActive(false);
	SaveAs.setActive(isSaving);
	OK.setActive(false);
	New.setActive(false);

	ShowChooseFile = isSaving;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ObstacleMenu::UpdateButtonsValues()
{
	for (int i = 0; i < Buttons.size(); i++)
		Buttons[i].setValue(FM.getSetting(i));

	VariantChanceButton.setValue(FM.getSetting(Buttons.size()));
}