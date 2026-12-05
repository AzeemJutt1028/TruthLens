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


// adds one sample article
void addSample(int id, string title, string source, string author, string keywords)
{
	Article* a = new Article(id, title, source, author, "Sample content for article " + title);
	addKeywordsFromLine(a, keywords);
	if (!registerArticle(a))
	{
		delete a;
	}
}

// preloads the 8 sample articles
void preloadSamples()
{
	addSample(1, "Government announces new budget", "BBC", "Ali Khan", "budget, government, economy");
	addSample(2, "Inflation rises as budget passes", "Dawn", "Sara Ahmed", "budget, economy, inflation");
	addSample(3, "SHOCKING!!! Secret cure exposed", "HealthBuzz", "", "health, cure, secret");
	addSample(4, "Miracle diet melts fat in days", "FitDaily", "Zain Ali", "health, diet, cure");
	addSample(5, "New cricket series announced", "Geo News", "Hamza Raza", "cricket, sports, series");
	addSample(6, "You won't believe what this star did", "CelebGossip", "", "celebrity, gossip");
	addSample(7, "Doctors discuss benefits of walking", "Reuters", "", "health, walking, doctors");
	addSample(8, "Local blog says budget is a lie", "CityBlog", "Omar", "budget, government, lie");
}

int main()
{
	preloadSamples();
	int choice;
	do
	{
		showMenu();
		choice = readInt("Enter choice: ");
		switch (choice)
		{
		case 1:
			addArticle();
			break;
		case 2:
			searchById();
			break;
		case 3:
			showAllArticles();
			break;
		case 4:
			showSortedArticles();
			break;
		case 5:
			showRelatedStories();
			break;
		case 6:
			showTop3();
			break;
		case 7:
			showFlaggedArticles();
			break;
		case 0:
			cout << "Goodbye!" << endl;
			break;
		default:
			cout << "Invalid choice. Try again." << endl;
		}
	} while (choice != 0);
	system("pause");
	return 0;
}
