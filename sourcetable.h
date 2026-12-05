#pragma once
#include"structs.h"

class SourceNode
{
public:
	string name;
	bool trusted;
	SourceNode* next;
	SourceNode(string name, bool trusted)
	{
		this->name = name;
		this->trusted = trusted;
		this->next = nullptr;
	}
};

class SourceTable
{
public:
	SourceNode* buckets[11];
	SourceTable()
	{
		for (int i = 0; i < 11; i++)
		{
			this->buckets[i] = nullptr;
		}
		addSource("BBC", true);
		addSource("Dawn", true);
		addSource("Reuters", true);
		addSource("Geo News", true);
	}
	// sum of letters % 11
	int hashFunc(string name)
	{
		int sum = 0;
		for (int i = 0; i < (int)name.length(); i++)
		{
			sum = sum + (unsigned char)name[i];
		}
		return sum % 11;
	}
	// adds a source with its trust value
	void addSource(string name, bool trusted)
	{
		name = toLowerStr(trimSpaces(name));
		SourceNode* newNode = new SourceNode(name, trusted);
		int index = hashFunc(name);
		newNode->next = buckets[index];
		buckets[index] = newNode;
	}
	// returns true if the source is in the table and trusted
	bool isTrusted(string source)
	{
		source = toLowerStr(trimSpaces(source));
		SourceNode* temp = buckets[hashFunc(source)];
		while (temp != nullptr)
		{
			if (temp->name == source)
			{
				return temp->trusted;
			}
			temp = temp->next;
		}
		return false;
	}
};

SourceTable sourceTable;
