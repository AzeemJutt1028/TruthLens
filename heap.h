#pragma once
#include"structs.h"
#include"keywords.h"

class MinHeap
{
public:
	Article* arr[MAX];
	int heapSize;
	MinHeap()
	{
		this->heapSize = 0;
		for (int i = 0; i < MAX; i++)
		{
			this->arr[i] = nullptr;
		}
	}
	// returns true when the heap has no articles
	bool isEmpty()
	{
		return heapSize == 0;
	}
	// moves the item at index i up until the parent is smaller
	void heapifyUp(int i)
	{
		while (i > 0)
		{
			int parent = (i - 1) / 2;
			if (arr[parent]->score <= arr[i]->score)
			{
				break;
			}
			Article* temp = arr[parent];
			arr[parent] = arr[i];
			arr[i] = temp;
			i = parent;
		}
	}
	// moves the item at index i down until both children are bigger
	void heapifyDown(int i)
	{
		while (true)
		{
			int left = 2 * i + 1;
			int right = 2 * i + 2;
			int smallest = i;
			if (left < heapSize && arr[left]->score < arr[smallest]->score)
			{
				smallest = left;
			}
			if (right < heapSize && arr[right]->score < arr[smallest]->score)
			{
				smallest = right;
			}
			if (smallest == i)
			{
				break;
			}
			Article* temp = arr[smallest];
			arr[smallest] = arr[i];
			arr[i] = temp;
			i = smallest;
		}
	}
	// adds an article at the end and fixes the heap
	void heapInsert(Article* a)
	{
		if (heapSize >= MAX)
		{
			cout << "Heap is full." << endl;
			return;
		}
		arr[heapSize] = a;
		heapSize++;
		heapifyUp(heapSize - 1);
	}
	// removes and returns the lowest score article
	Article* extractMin()
	{
		if (heapSize == 0)
		{
			return nullptr;
		}
		Article* minItem = arr[0];
		heapSize--;
		arr[0] = arr[heapSize];
		arr[heapSize] = nullptr;
		heapifyDown(0);
		return minItem;
	}
	// prints the n most suspicious articles without damaging the real heap
	void showSuspicious(int n)
	{
		if (heapSize == 0)
		{
			cout << "No articles in the heap." << endl;
			return;
		}
		MinHeap temp = *this;
		for (int i = 0; i < n && !temp.isEmpty(); i++)
		{
			Article* a = temp.extractMin();
			cout << (i + 1) << ". ";
			printShort(a);
		}
	}
};

MinHeap suspiciousHeap;
