#include<iostream>
#include<string>
#include"menu.h"
#include"evaluate.h"
using namespace std;

// runs one article through all data structures, returns false if rejected
bool registerArticle(Article* a)
{
	if (total >= MAX)
	{
		cout << "Article limit reached (" << MAX << ")." << endl;
		return false;
	}
	if (!articleTable.insertArticle(a))
	{
		cout << "An article with ID " << a->id << " already exists. Rejected." << endl;
		return false;
	}
	a->index = total;
	all[total] = a;
	total++;
	evaluate(a);
	scoreTree.insertBST(a);
	articleGraph.connectArticle(a);
	suspiciousHeap.heapInsert(a);
	if (a->score < 40)
	{
		flaggedList.addFlagged(a);
	}
	return true;
}

// option 1: reads an article from the user and registers it
void addArticle()
{
	int id = readInt("Enter ID: ");
	if (articleTable.searchArticle(id) != nullptr)
	{
		cout << "An article with ID " << id << " already exists. Rejected." << endl;
		return;
	}
	string title, source, author, content, keywords;
	cout << "Enter title: ";
	getline(cin, title);
	cout << "Enter source: ";
	getline(cin, source);
	cout << "Enter author (leave empty for none): ";
	getline(cin, author);
	cout << "Enter content: ";
	getline(cin, content);
	cout << "Enter keywords separated by commas: ";
	getline(cin, keywords);
	Article* a = new Article(id, trimSpaces(title), trimSpaces(source), trimSpaces(author), content);
	addKeywordsFromLine(a, keywords);
	if (!registerArticle(a))
	{
		delete a;
		return;
	}
	cout << "Article added. Score = " << a->score << " (" << getResult(a->score) << ")" << endl;
}