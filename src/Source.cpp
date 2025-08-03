#include <iostream>

#include "FileLoader.h"

// Data Saving and Loading
// Easy to use and implement for future projects

/*
	How to use:
	File are storage objects for data but are useless on their own.
	To use a file you must load it into a file loader
	This class manages saving and the loading of data
	Data can be easily accessed from a file once loaded
	Data is stored in a hierarchy

	To access data:
	Accepted Data: String, int, float, boolean

	An example of setting data
	gameData["Player"]["Name"].SetData("Player")

	An example of retrieving data
	std::string playerName = std::get<std::string>(gameData["Player"]["name"].GetData());
*/

int main()
{
	File gameData;
	FileLoader fileLoader(gameData);

	if (fileLoader.LoadFile("Data/GameData.dat"))
	{
		// Example Usage
		gameData["Monster"]["Inventory"]["Bow"]["Durability"].SetData(20);
		gameData["Levels"]["Church"]["Temperature"].SetData(21.2f);
		gameData["Player"]["name"].SetData("Criv");
		fileLoader.SaveFile();
	}

	return 0;
}