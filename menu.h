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


// option 2: search by id in the hash table
void searchById()
{
	int id = readInt("Enter article ID: ");
	Article* a = articleTable.searchArticle(id);
	if (a == nullptr)
	{
		cout << "No article found with ID " << id << endl;
		return;
	}
	printArticle(a);
}

// option 3: show everything from the hash table
void showAllArticles()
{
	articleTable.displayAll();
}

// option 4: in-order traversal of the BST
void showSortedArticles()
{
	cout << "Articles from lowest to highest score:" << endl;
	scoreTree.inorder();
}

// option 5: BFS from the chosen article
void showRelatedStories()
{
	int id = readInt("Enter article ID: ");
	Article* a = articleTable.searchArticle(id);
	if (a == nullptr)
	{
		cout << "No article found with ID " << id << endl;
		return;
	}
	cout << "Related stories of: " << a->title << endl;
	showRelated(articleGraph, a->index);
}

// option 6: top 3 from the min-heap
void showTop3()
{
	cout << "Top 3 most suspicious articles:" << endl;
	suspiciousHeap.showSuspicious(3);
}

// option 7: flagged linked list
void showFlaggedArticles()
{
	cout << "Flagged articles:" << endl;
	flaggedList.showFlagged();
}
