#pragma once
#include<cstdlib>
#include"structs.h"
#include"keywords.h"
#include"flagged.h"
#include"hashtable.h"
#include"bst.h"
#include"graph.h"
#include"traversal.h"
#include"heap.h"

// reads a whole number safely, asks again if a letter is typed
int readInt(string prompt)
{
	string line;
	while (true)
	{
		cout << prompt;
		if (!getline(cin, line))
		{
			cout << endl;
			exit(0);
		}
		line = trimSpaces(line);
		bool ok = (line.length() > 0 && line.length() < 9);
		for (int i = 0; i < (int)line.length() && ok; i++)
		{
			if (!isdigit((unsigned char)line[i]))
			{
				ok = false;
			}
		}
		if (ok)
		{
			int value = 0;
			for (int i = 0; i < (int)line.length(); i++)
			{
				value = value * 10 + (line[i] - '0');
			}
			return value;
		}
		cout << "Please enter a valid number." << endl;
	}
}

// prints the main menu
void showMenu()
{
	cout << endl;
	cout << "========== TruthLens ==========" << endl;
	cout << "1. Add article (auto-scores it)" << endl;
	cout << "2. Search article by ID" << endl;
	cout << "3. Show all articles" << endl;
	cout << "4. Show articles sorted by score" << endl;
	cout << "5. Show related stories of an article" << endl;
	cout << "6. Show top 3 most suspicious articles" << endl;
	cout << "7. Show all flagged articles" << endl;
	cout << "0. Exit" << endl;
	cout << "===============================" << endl;
}