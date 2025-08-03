#include "FileLoader.h"

FileLoader::FileLoader(File& fileRef)
	:file(fileRef), fileTree(fileRef.tree)
{
	cDir = std::filesystem::current_path().string();
}

FileLoader::~FileLoader()
{
	CloseFile();
}

bool FileLoader::LoadFile(const std::string& file)
{
	if (buffer_file.is_open())
	{
		buffer_file.close();
	}

	fileTree.Reset();

	buffer_file = std::fstream(cDir + "/" + file, std::ios::in | std::ios::out);

	if (buffer_file.is_open())
	{
		Tokenizer();
		CurrentFileName = file;
		return true;
	}

	return false;
}

void FileLoader::CloseFile()
{
	if (buffer_file.is_open())
	{
		buffer_file.close();
	}
}

void FileLoader::SaveFile()
{
	CloseFile();

	buffer_file = std::fstream(cDir + "/" + CurrentFileName, std::ios::out | std::ios::trunc);

	if (!buffer_file.is_open())
	{
		return;
	}

	buffer_file << fileTree.ToString();

	buffer_file.close();

	buffer_file.open(cDir + "/" + CurrentFileName, std::ios::in);
}

void FileLoader::Tokenizer()
{
    fileTree.Reset();
    buffer_file.clear();
    buffer_file.seekg(0, std::ios::beg);

    std::string key;
    std::string token;
    bool readingValue = false;
    char c;

    while (buffer_file.get(c))
    {
        if (!readingValue)
        {
            if (isspace(static_cast<unsigned char>(c)))
                continue;

            if (c == '{')
            {
                if (!token.empty())
                {
                    fileTree.AddBranch(token);
                    fileTree.StepForward(token);
                    token.clear();
                }
                continue;
            }
            else if (c == '}')
            {
                fileTree.StepBack();
                continue;
            }
            else if (c == '=')
            {
                key = token;
                token.clear();
                readingValue = true;
                continue;
            }
            else
            {
                token += c;
            }
        }
        else
        {
            if (token.empty() && isspace(static_cast<unsigned char>(c)))
                continue;

            if (token.empty() && c == '"')
            {
                token += c;
                while (buffer_file.get(c))
                {
                    token += c;
                    if (c == '"')
                        break;
                }
            }
            else
            {
                while (c != '{' && c != '}' && !isspace(static_cast<unsigned char>(c)))
                {
                    token += c;
                    if (!buffer_file.get(c))
                        break;
                }
            }

            auto type = GetDataType(token);
            fileTree.AddBranch(key);
            fileTree.StepForward(key);
            fileTree.CurrentNode()->SetData(ConvertData(token, type));
            fileTree.StepBack();

            token.clear();
            readingValue = false;

            if (c == '{' || c == '}')
                buffer_file.unget();
        }
    }
}

FileLoader::DataTypes FileLoader::GetDataType(const std::string& in)
{
	std::string stripped = StripQuotes(in);

	if (stripped == "true" || stripped == "false")
	{
		return DataTypes::Bool;
	}

	try {
		std::stoi(stripped);
		return DataTypes::Int;
	}
	catch (...)
	{

	}

	try {
		std::stof(stripped);
		return DataTypes::Float;
	}
	catch (...)
	{

	}

	return DataTypes::String;
}

std::variant<int, float, std::string, bool> FileLoader::ConvertData(const std::string& in, DataTypes type)
{
	std::string stripped = StripQuotes(in);
	switch (type)
	{
	case DataTypes::Int:
		return std::stoi(stripped);
		break;

	case DataTypes::Float:
		return std::stof(stripped);
		break;

	case DataTypes::String:
		return stripped;
		break;

	case DataTypes::Bool:
		if (stripped == "true")
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

std::string FileLoader::StripQuotes(const std::string& in)
{
	if (in.size() >= 2 && in.front() == '"' && in.back() == '"') {
		return in.substr(1, in.size() - 2);
	}
	return in;
}
