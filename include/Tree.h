#pragma once
#include <iostream>

class RedBlackTree
{
public:
	RedBlackTree()
	{
		NIL = new Node();
		NIL->color = false;
		NIL->left = NIL->right = NIL;
		NIL->parent = NIL;
		root = NIL;
	}
	struct Node
	{
		int key;
		bool color;
		Node* left;
		Node* right;
		Node* parent;
	};
	void insert(int key);
	void remove(int key);
	void print() { printHelper(root, 0); }
	Node* search(int key);
	Node* getRoot() { return root; }
	Node* getNil() { return NIL; }

private:
	Node* root;
	Node* NIL;
	void fixInsert(Node* node);
	void fixDelete(Node* node);
	void rotateLeft(Node* x);
	void rotateRight(Node* x);
	void printHelper(Node* node, int indent)
	{
		if (node == NIL) return;

		printHelper(node->right, indent + 4);

		for (int i = 0; i < indent; i++) std::cout << " ";
		std::cout << node->key << (node->color ? "(R)" : "(B)") << "\n";
		printHelper(node->left, indent + 4);
	}


};