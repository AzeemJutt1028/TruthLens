#pragma once
#include"structs.h"
#include"keywords.h"

class FlaggedList
{
public:
	FlaggedNode* head;
	FlaggedList()
	{
		this->head = nullptr;
	}
	// returns true when no article is flagged
	bool isEmpty()
	{
		return head == nullptr;
	}
	// adds a flagged article at the end of the list
	void addFlagged(Article* a)
	{
		FlaggedNode* newNode = new FlaggedNode(a);
		if (head == nullptr)
		{
			head = newNode;
			return;
		}
		FlaggedNode* temp = head;
		while (temp->next != nullptr)
		{
			temp = temp->next;
		}
		temp->next = newNode;
	}
	// prints title, source and score of every flagged article
	void showFlagged()
	{
		if (head == nullptr)
		{
			cout << "No flagged articles." << endl;
			return;
		}
		FlaggedNode* temp = head;
		while (temp != nullptr)
		{
			printShort(temp->data);
			temp = temp->next;
		}
	}
	// searches the flagged list by article id
	Article* searchFlagged(int id)
	{
		FlaggedNode* temp = head;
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
};

FlaggedList flaggedList;