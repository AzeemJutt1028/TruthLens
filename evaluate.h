#pragma once
#include"structs.h"
#include"sourcetable.h"

// returns true if the title has a clickbait word
bool hasClickbait(string title)
{
	string t = toLowerStr(title);
	string words[6] = { "shocking", "unbelievable", "you won't believe", "secret", "exposed", "miracle" };
	for (int i = 0; i < 6; i++)
	{
		if (t.find(words[i]) != string::npos)
		{
			return true;
		}
	}
	return false;
}

// returns true if the title is all capitals or has "!!!"
bool isShouting(string title)
{
	if (title.find("!!!") != string::npos)
	{
		return true;
	}
	bool hasLetter = false;
	for (int i = 0; i < (int)title.length(); i++)
	{
		unsigned char c = (unsigned char)title[i];
		if (islower(c))
		{
			return false;
		}
		if (isupper(c))
		{
			hasLetter = true;
		}
	}
	return hasLetter;
}

// applies the 5 scoring rules, saves score and flag inside the article
int evaluate(Article* a)
{
	int s = 50;
	if (sourceTable.isTrusted(a->source))
	{
		s = s + 20;
	}
	else
	{
		s = s - 10;
	}
	if (a->author != "")
	{
		s = s + 10;
	}
	else
	{
		s = s - 10;
	}
	if (hasClickbait(a->title))
	{
		s = s - 15;
	}
	if (isShouting(a->title))
	{
		s = s - 10;
	}
	a->score = s;
	a->flagged = (s < 40);
	return s;
}
