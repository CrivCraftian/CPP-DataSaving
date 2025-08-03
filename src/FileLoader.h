#pragma once
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <variant>
#include "Tree.h"
#include "File.h"

class FileLoader
{
public:
	enum class DataTypes {
		Int,
		Float,
		String,
		Bool
	};

	FileLoader(File& fileRef);
	~FileLoader();

	bool LoadFile(const std::string& file);
	void CloseFile();

	void SaveFile();

private:
	void Tokenizer();
	DataTypes GetDataType(const std::string& in);
	std::variant<int, float, std::string, bool> ConvertData(const std::string& in, DataTypes type);
	std::string StripQuotes(const std::string& in);

	File& file;

	std::string cDir;

	std::fstream buffer_file;

	std::string CurrentFileName;

	Tree<std::variant<int, float, std::string, bool>>& fileTree;
};

