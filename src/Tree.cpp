#include "Tree.h"

void RedBlackTree::rotateLeft(Node* x)
{
	Node* y = x->right;
	x->right = y->left;


	if (y->left != NIL)
	{
		y->left->parent = x;
	}
	y->parent = x->parent;
	if (x->parent == NIL)
	{
		root = y;
	}
	else if (x == x->parent->left)
	{
		x->parent->left = y;
	}
	else
	{
		x->parent->right = y;
	}
	y->left = x;
	x->parent = y;

}

void RedBlackTree::rotateRight(Node* x)
{
	Node* y = x->left;
	x->left = y->right;
	if (y->right != NIL)
	{
		y->right->parent = x;
	}
	y->parent = x->parent;
	if (x->parent == NIL)
	{
		root = y;
	}
	else if (x == x->parent->left)
	{
		x->parent->left = y;
	}
	else
	{
		x->parent->right = y;
	}
	y->right = x;
	x->parent = y;
}

void RedBlackTree::fixInsert(Node* node)
{
	if (node == root)
	{
		node->color = false;
		return;
	}
	while (node != root && node->parent->color == true)
	{
		if (node->parent == node->parent->parent->left)
		{
			Node* uncle = node->parent->parent->right;

			if (uncle->color == true)
			{
				node->parent->color = false;
				uncle->color = false;
				node->parent->parent->color = true;
				node = node->parent->parent;
			}
			else
			{
				if (node == node->parent->right)
				{
					node = node->parent;
					rotateLeft(node);
				}

				node->parent->color = false;
				node->parent->parent->color = true;
				rotateRight(node->parent->parent);
			}

		}
		else
		{
			Node* uncle = node->parent->parent->left;
			if (uncle->color == true)
			{
				node->parent->color = false;
				uncle->color = false;
				node->parent->parent->color = true;
				node = node->parent->parent;
			}
			else
			{
				if (node == node->parent->left)
				{
					node = node->parent;
					rotateRight(node);
				}

				node->parent->color = false;
				node->parent->parent->color = true;
				rotateLeft(node->parent->parent);

			}

		}
	}

	root->color = false;
}


void RedBlackTree::fixDelete(RedBlackTree::Node* node)
{
	while (node != root && node->color == false)
	{
		Node* parent = node->parent;
		Node* sibling;
		if (parent->left == node)
		{
			sibling = parent->right;
		}
		else
		{
			sibling = parent->left;
		}


		if (sibling->color == true)
		{
			sibling->color = false;
			parent->color = true;
			if (node == parent->left)
			{
				rotateLeft(parent);
			}
			else
			{
				rotateRight(parent);
			}

			sibling = (parent->left == node) ? parent->right : parent->left;
		}


		if (sibling->left->color == false && sibling->right->color == false)
		{
			sibling->color = true;
			node = parent;
			continue;
		}

		if (node == parent->right)
		{
			if (sibling->left->color == false && sibling->right->color == true)
			{
				sibling->right->color = false;
				sibling->color = true;
				rotateLeft(sibling);
				sibling = parent->left;
			}
		}

		else
		{
			if (sibling->left->color == true && sibling->right->color == false)
			{
				sibling->right->color = false;
				sibling->color = true;
				rotateRight(sibling);
				sibling = parent->right;
			}

		}

		sibling->color = parent->color;
		parent->color = false;

		if (node == parent->right)
		{
			sibling->left->color = false;
			rotateRight(parent);
		}
		else
		{
			sibling->right->color = false;
			rotateLeft(parent);
		}

		break;
	}

	node->color = false;

}


void RedBlackTree::insert(int key)
{
	Node* node = new Node{ key, true, NIL, NIL, NIL };
	Node* parent = NIL;
	Node* current = root;
	if (root == NIL)
	{
		root = node;
		root->color = false;
		node->parent = NIL;
		return;

	}
	while (current != NIL)
	{
		parent = current;
		if (key < current->key)
		{
			current = current->left;
		}
		else {
			current = current->right;
		}
	}

	node->parent = parent;
	if (key < parent->key)
		parent->left = node;
	else
		parent->right = node;

	fixInsert(node);

}

RedBlackTree::Node* RedBlackTree::search(int key)
{
	Node* current = root;
	while (current != NIL && current->key != key)
	{
		if (key < current->key)
		{
			current = current->left;
		}
		else
		{
			current = current->right;
		}
	}

	return current;
}

void RedBlackTree::remove(int key)
{
	Node* n = search(key);
	if (n == NIL) return;
	Node* parent = n->parent;
	if (n->left == NIL && n->right == NIL)
	{
		bool n_color = n->color;
		if (n == root)
		{
			root = NIL;
		}
		else if (parent->left == n)
		{
			parent->left = NIL;
		}
		else
		{
			parent->right = NIL;
		}
		if (n_color == false)
		{
			NIL->parent = parent;
			fixDelete(NIL);
		}

		delete n;
		return;
	}
	if (n->left == NIL || n->right == NIL)
	{
		Node* child = (n->left != NIL) ? n->left : n->right;
		bool n_color = n->color;

		if (n == root)
		{
			root = child;
			child->parent = NIL;
		}
		else if (n->parent->left == n)
		{
			n->parent->left = child;
			child->parent = n->parent;
		}
		else
		{
			n->parent->right = child;
			child->parent = n->parent;
		}

		if (n_color == false)
			fixDelete(child);
		delete n;
		return;
	}

	Node* successor = n->right;
	while (successor->left != NIL)
	{
		successor = successor->left;
	}

	int successor_key = successor->key;
	n->key = successor->key;

	Node* child = (successor->left != NIL) ? successor->left : successor->right;
	bool successor_color = successor->color;
	if (successor == root)
	{
		root = child;
		child->parent = NIL;
	}
	else if (successor->parent->left == successor)
	{
		successor->parent->left = child;
		child->parent = successor->parent;
	}
	else
	{
		successor->parent->right = child;
		child->parent = successor->parent;
	}

	if (successor_color == false)
		fixDelete(child);

	delete successor;
}





