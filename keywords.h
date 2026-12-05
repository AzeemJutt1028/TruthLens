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

// returns how many keywords two articles share
int countCommon(Article* a, Article* b)
{
	int count = 0;
	for (KeywordNode* x = a->keywords; x != nullptr; x = x->next)
	{
		for (KeywordNode* y = b->keywords; y != nullptr; y = y->next)
		{
			if (x->word == y->word)
			{
				count++;
				break;
			}
		}
	}
	return count;
}

// returns the credibility label for a score
string getResult(int score)
{
	if (score < 40)
	{
		return "Flagged (misleading)";
	}
	if (score < 60)
	{
		return "Questionable";
	}
	return "Credible";
}

// prints every detail of one article
void printArticle(Article* a)
{
	cout << "----------------------------------------" << endl;
	cout << "ID       : " << a->id << endl;
	cout << "Title    : " << a->title << endl;
	cout << "Source   : " << a->source << endl;
	cout << "Author   : " << (a->author == "" ? "none" : a->author) << endl;
	cout << "Content  : " << a->content << endl;
	cout << "Keywords : ";
	printKeywords(a);
	cout << endl;
	cout << "Score    : " << a->score << " (" << getResult(a->score) << ")" << endl;
}

// prints one article on a single line
void printShort(Article* a)
{
	cout << "[ID " << a->id << "] " << a->title << " | " << a->source << " | score " << a->score << endl;
}
