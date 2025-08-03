#pragma once
#include "Tree.h"
#include <variant>

class FileLoader;

class File
{
public:
	using ValueType = std::variant<int, float, std::string, bool>;

	Node<ValueType>& operator[](const std::string& identifier)
	{
		return tree[identifier];
	}

private:
	Tree<ValueType> tree;

	friend class FileLoader;
};

