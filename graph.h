#pragma once
#include"structs.h"
#include"keywords.h"

class Graph
{
public:
	GraphEdge* adj[MAX];
	Graph()
	{
		for (int i = 0; i < MAX; i++)
		{
			this->adj[i] = nullptr;
		}
	}
	// adds a directed edge u -> v at the end of u's list
	void addDirected(int u, int v)
	{
		GraphEdge* newEdge = new GraphEdge(v);
		if (adj[u] == nullptr)
		{
			adj[u] = newEdge;
			return;
		}
		GraphEdge* temp = adj[u];
		while (temp->next != nullptr)
		{
			temp = temp->next;
		}
		temp->next = newEdge;
	}
	// adds an edge in both directions
	void addEdge(int u, int v)
	{
		addDirected(u, v);
		addDirected(v, u);
	}
	// links the new article to every older article sharing 2 or more keywords
	void connectArticle(Article* a)
	{
		for (int i = 0; i < a->index; i++)
		{
			if (countCommon(all[i], a) >= 2)
			{
				addEdge(a->index, i);
			}
		}
	}
	// prints the adjacency list of the whole graph
	void display()
	{
		if (total == 0)
		{
			cout << "Graph is empty." << endl;
			return;
		}
		for (int i = 0; i < total; i++)
		{
			cout << "Article " << all[i]->id << " -> ";
			GraphEdge* temp = adj[i];
			if (temp == nullptr)
			{
				cout << "none";
			}
			while (temp != nullptr)
			{
				cout << all[temp->to]->id;
				if (temp->next != nullptr)
				{
					cout << ", ";
				}
				temp = temp->next;
			}
			cout << endl;
		}
	}
};

Graph articleGraph;
