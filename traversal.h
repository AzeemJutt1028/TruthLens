#pragma once
#include"graph.h"

// BFS: prints every article reachable from start, nearest first
void showRelated(Graph& g, int start)
{
	bool visited[MAX];
	int dist[MAX];
	int queue[MAX];
	int front = 0;
	int rear = 0;
	for (int i = 0; i < MAX; i++)
	{
		visited[i] = false;
		dist[i] = 0;
	}
	visited[start] = true;
	queue[rear] = start;
	rear++;
	int found = 0;
	while (front < rear)
	{
		int u = queue[front];
		front++;
		GraphEdge* temp = g.adj[u];
		while (temp != nullptr)
		{
			int v = temp->to;
			if (!visited[v])
			{
				visited[v] = true;
				dist[v] = dist[u] + 1;
				queue[rear] = v;
				rear++;
				cout << "  (distance " << dist[v] << ") ";
				printShort(all[v]);
				found++;
			}
			temp = temp->next;
		}
	}
	if (found == 0)
	{
		cout << "  Related stories: none" << endl;
	}
}

// helper for DFS
void dfsHelper(Graph& g, int u, bool visited[])
{
	visited[u] = true;
	GraphEdge* temp = g.adj[u];
	while (temp != nullptr)
	{
		if (!visited[temp->to])
		{
			cout << "  ";
			printShort(all[temp->to]);
			dfsHelper(g, temp->to, visited);
		}
		temp = temp->next;
	}
}

// DFS: prints the same group of related articles, going deep first
void dfs(Graph& g, int start)
{
	bool visited[MAX];
	for (int i = 0; i < MAX; i++)
	{
		visited[i] = false;
	}
	dfsHelper(g, start, visited);
}
