#pragma once
#include"structs.h"
#include"keywords.h"

class BST
{
public:
	BSTNode* root;
	BST()
	{
		this->root = nullptr;
	}
	// recursive insert: smaller goes left, larger or equal goes right
	BSTNode* insertRec(BSTNode* node, Article* a)
	{
		if (node == nullptr)
		{
			return new BSTNode(a);
		}
		if (a->score < node->data->score)
		{
			node->left = insertRec(node->left, a);
		}
		else
		{
			node->right = insertRec(node->right, a);
		}
		return node;
	}
	// inserts an article using its score as key
	void insertBST(Article* a)
	{
		root = insertRec(root, a);
	}
	// recursive in-order print
	void inorderRec(BSTNode* node)
	{
		if (node == nullptr)
		{
			return;
		}
		inorderRec(node->left);
		printShort(node->data);
		inorderRec(node->right);
	}
	// prints articles from lowest to highest score
	void inorder()
	{
		if (root == nullptr)
		{
			cout << "No articles in the tree." << endl;
			return;
		}
		inorderRec(root);
	}
	// recursive search, prints every article with this score
	int searchRec(BSTNode* node, int s)
	{
		if (node == nullptr)
		{
			return 0;
		}
		int count = 0;
		if (s < node->data->score)
		{
			return searchRec(node->left, s);
		}
		if (s == node->data->score)
		{
			printShort(node->data);
			count = 1;
		}
		return count + searchRec(node->right, s);
	}
	// finds articles with the given score
	void searchByScore(int s)
	{
		if (searchRec(root, s) == 0)
		{
			cout << "No article with score " << s << endl;
		}
	}
};

BST scoreTree;
