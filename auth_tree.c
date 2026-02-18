#include <stdio.h>
#include <stdlib.h>

/**
 * struct Node - BST node for command authorization
 * @level: Security level (key)
 * @left: Left child
 * @right: Right child
 */
typedef struct Node
{
	int level;
	struct Node *left;
	struct Node *right;
} node_t;

/**
 * insert - Inserts a new security level into the BST
 * @root: Pointer to the root
 * @level: Security level to add
 * Return: Pointer to updated root
 */
node_t *insert(node_t *root, int level)
{
	if (root == NULL)
	{
		node_t *new = malloc(sizeof(node_t));
		new->level = level;
		new->left = new->right = NULL;
		return (new);
	}
	if (level < root->level)
		root->left = insert(root->left, level);
	else
		root->right = insert(root->right, level);
	return (root);
}

/**
 * main - Entry point for command authorization BST
 * Return: Always 0
 */
int main(void)
{
	node_t *root = NULL;

	root = insert(root, 50);
	insert(root, 30);
	insert(root, 70);
	printf("Security tree root level: %d\n", root->level);
	return (0);
}
