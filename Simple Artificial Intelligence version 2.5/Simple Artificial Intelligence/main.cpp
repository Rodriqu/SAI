#include "Level.h"
#include "LoadLevelFromFile.h"
#include <cstdlib>
#include <ctime>

//-------------------------------------------------------------------------------------------------------------------------------------------

int main()
{
	srand(time(NULL));

	Level * level = LoadLevelFromFile("Levelinfo.txt");
	level->GameLoop();

	return 0;
}