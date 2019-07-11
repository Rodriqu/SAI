#include "SearchForFiles.h"
#include <experimental\filesystem>

namespace fs = std::experimental::filesystem;

std::vector <std::string> SearchForFiles(std::string ext)
{
	std::vector <std::string> temp;

	if (fs::exists(fs::current_path()) && fs::is_directory(fs::current_path()))
	{
		for (const auto& entry : fs::directory_iterator(fs::current_path()))
		{
			std::string filename = entry.path().filename().string();
			std::string extension = entry.path().extension().string();
			
			if (ext == extension) temp.push_back(filename);
		}
	}
	
	return temp;
}