#pragma once
#include"structs.h"
#include"keywords.h"

class ArticleTable
{
public:
	HashNode* buckets[11];
	ArticleTable()
	{
		for (int i = 0; i < 11; i++)
		{
			this->buckets[i] = nullptr;
		}
	}
	// returns the bucket number for an id
	int hashFunc(int id)
	{
		return id % 11;
	}
	// searches by id, returns the article or nullptr
	Article* searchArticle(int id)
	{
		HashNode* temp = buckets[hashFunc(id)];
		while (temp != nullptr)
		{
			if (temp->data->id == id)
			{
				return temp->data;
			}
			temp = temp->next;
		}
		return nullptr;
	}
	// adds an article to its bucket chain, rejects a duplicate id
	bool insertArticle(Article* a)
	{
		if (searchArticle(a->id) != nullptr)
		{
			return false;
		}
		HashNode* newNode = new HashNode(a);
		int index = hashFunc(a->id);
		if (buckets[index] == nullptr)
		{
			buckets[index] = newNode;
			return true;
		}
		HashNode* temp = buckets[index];
		while (temp->next != nullptr)
		{
			temp = temp->next;
		}
		temp->next = newNode;
		return true;
	}
	// prints every bucket and its chain
	void displayAll()
	{
		if (total == 0)
		{
			cout << "No articles stored." << endl;
			return;
		}
		for (int i = 0; i < 11; i++)
		{
			if (buckets[i] == nullptr)
			{
				continue;
			}
			cout << "Bucket " << i << ":" << endl;
			HashNode* temp = buckets[i];
			while (temp != nullptr)
			{
				printArticle(temp->data);
				temp = temp->next;
			}
		}
	}
};

ArticleTable articleTable;
