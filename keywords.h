#pragma once
#include"structs.h"

// adds a keyword at the end of the article's keyword list
void addKeyword(Article* a, string w)
{
	KeywordNode* newNode = new KeywordNode(toLowerStr(w));
	if (a->keywords == nullptr)
	{
		a->keywords = newNode;
		return;
	}
	KeywordNode* temp = a->keywords;
	while (temp->next != nullptr)
	{
		temp = temp->next;
	}
	temp->next = newNode;
}

// reads keywords like "budget, economy" and adds each one to the list
void addKeywordsFromLine(Article* a, string line)
{
	string word = "";
	for (int i = 0; i <= (int)line.length(); i++)
	{
		if (i == (int)line.length() || line[i] == ',')
		{
			word = trimSpaces(word);
			if (word != "")
			{
				addKeyword(a, word);
			}
			word = "";
		}
		else
		{
			word = word + line[i];
		}
	}
}

// prints all keywords of one article
void printKeywords(Article* a)
{
	if (a->keywords == nullptr)
	{
		cout << "none";
		return;
	}
	KeywordNode* temp = a->keywords;
	while (temp != nullptr)
	{
		cout << temp->word;
		if (temp->next != nullptr)
		{
			cout << ", ";
		}
		temp = temp->next;
	}
}

