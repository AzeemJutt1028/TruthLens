#pragma once
#include<iostream>
#include<string>
#include<cctype>
using namespace std;

#define MAX 50

// converts a string to lower case
string toLowerStr(string s)
{
	for (int i = 0; i < (int)s.length(); i++)
	{
		s[i] = (char)tolower((unsigned char)s[i]);
	}
	return s;
}

// removes spaces from the start and end of a string
string trimSpaces(string s)
{
	int start = 0;
	int end = (int)s.length() - 1;
	while (start <= end && isspace((unsigned char)s[start]))
	{
		start++;
	}
	while (end >= start && isspace((unsigned char)s[end]))
	{
		end--;
	}
	return s.substr(start, end - start + 1);
}

class KeywordNode
{
public:
	string word;
	KeywordNode* next;
	KeywordNode(string word)
	{
		this->word = word;
		this->next = nullptr;
	}
};

class Article
{
public:
	int id;
	int index;
	string title, source, author, content;
	int score;
	bool flagged;
	KeywordNode* keywords;
	Article(int id, string title, string source, string author, string content)
	{
		this->id = id;
		this->index = -1;
		this->title = title;
		this->source = source;
		this->author = author;
		this->content = content;
		this->score = 0;
		this->flagged = false;
		this->keywords = nullptr;
	}
};
class HashNode
{
public:
	Article* data;
	HashNode* next;
	HashNode(Article* data)
	{
		this->data = data;
		this->next = nullptr;
	}
};

class BSTNode
{
public:
	Article* data;
	BSTNode* left;
	BSTNode* right;
	BSTNode(Article* data)
	{
		this->data = data;
		this->left = nullptr;
		this->right = nullptr;
	}
};

class GraphEdge
{
public:
	int to;
	GraphEdge* next;
	GraphEdge(int to)
	{
		this->to = to;
		this->next = nullptr;
	}
};

class FlaggedNode
{
public:
	Article* data;
	FlaggedNode* next;
	FlaggedNode(Article* data)
	{
		this->data = data;
		this->next = nullptr;
	}
};

// every article is stored here once, position in this array = graph index
Article* all[MAX];
int total = 0;