#pragma once

#include <vector>
#include <unordered_map>
#include <map>
#include <memory>
#include <string>
#include <exception>
#include <stdexcept>
#include <sstream>
#include <variant>

template<typename U>
std::string TemplateToString(const U& value)
{
	std::ostringstream oss;
	oss << value;
	return oss.str();
}

template<typename... Ts>
std::string TemplateToString(const std::variant<Ts...>& v)
{
	return std::visit([](auto&& arg) -> std::string {
		std::ostringstream oss;
		oss << arg;
		return oss.str();
		}, v);
}

template<typename T>
struct Node
{
public:
	Node() = default;

	~Node() = default;

	Node& operator[](const std::string& identifier)
	{
		auto it = childrenNodes.find(identifier);

		if (it != childrenNodes.end())
		{
			return *(it->second);
		}
		else
		{
			return AddNode(identifier, std::make_unique<Node>());
		}
	}

	Node* TryGetChild(const std::string& identifier)
	{
		auto it = childrenNodes.find(identifier);
		if (it != childrenNodes.end())
		{
			return it->second.get();
		}
		return nullptr;
	}

	T& GetData()
	{
		return data;
	}

	bool HasChildren()
	{
		if (!childrenNodes.empty()) return true;
		return false;
	}

	const T& GetData() const { return data; };

	void SetData(const T& dataIN)
	{
		data = dataIN;
	}

	const std::string& GetIdentifier()
	{
		return id;
	}

	const std::string& GetIdentifier() const { return id; };

	bool RemoveChild(const std::string& identifier)
	{
		auto it = childrenNodes.find(identifier);
		if (it != childrenNodes.end())
		{
			childrenNodes.erase(it);
			return true;
		}
		return false;
	}

	void ClearChildren()
	{
		childrenNodes.clear();
	}


private:
	Node& AddNode(std::string identifier, std::unique_ptr<Node> child) {
		child->ParentNode = this;
		child->id = identifier;
		Node* raw = child.get();
		childrenNodes[identifier] = std::move(child);
		return *raw;
	}

	std::string id = "";

	T data;

	std::map<std::string, std::unique_ptr<Node>> childrenNodes;

	Node* ParentNode = nullptr;

	template<typename U> friend class Tree;
};

template <typename T>
class Tree
{
public:
	Tree() 
	{
		root = std::make_unique<Node<T>>();
		currentNode = root.get();
	};
	~Tree() = default;

	Node<T>& operator[](const std::string& identifier)
	{
		if (!root) 
			throw std::runtime_error("Tree is empty");
		return (*root)[identifier];
	}

	Node<T>* CurrentNode()
	{
		if (!currentNode) return nullptr;

		return currentNode;
	}

	void AddBranch(const std::string& identifier) {
		if (!currentNode)
		{
			return;
		}

		currentNode->AddNode(identifier, std::make_unique<Node<T>>());
	}

	void StepForward(const std::string& identifier)
	{
		if (!currentNode)
		{
			return;
		}

		auto it = currentNode->childrenNodes.find(identifier);

		if (it == currentNode->childrenNodes.end())
		{
			return;
		}

		currentNode = it->second.get();
	}

	void StepBack()
	{
		if (currentNode->ParentNode != nullptr)
		{
			currentNode = currentNode->ParentNode;
		}
	}

	void ReturnToRoot()
	{
		currentNode = root.get();
	}

	void Reset()
	{
		root = std::make_unique<Node<T>>();
		currentNode = root.get();
	}

	std::string ToString(int indent = 0)
	{
		std::ostringstream out;
		ToStringHelper(*root, out, 0);
		return out.str();
	}

private:
	void ToStringHelper(const Node<T>& node, std::ostringstream& out, int indentLevel)
	{
		std::string indent(indentLevel, '\t');

		for (const auto& [key, child] : node.childrenNodes)
		{
			if (child->HasChildren())
			{
				out << indent << key << " {\n";
				ToStringHelper(*child, out, indentLevel + 1);
				out << indent << "}\n";
			}
			else
			{
				out << indent << key << " = \"" << TemplateToString(child->data) << "\"\n";
			}
		}
	}

	std::unique_ptr<Node<T>> root;
	Node<T>* currentNode;
};