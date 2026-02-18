#include <stdio.h>
#include <stdlib.h>

/**
 * struct HuffNode - Huffman tree node
 * @freq: Frequency of character
 * @left: Left child
 * @right: Right child
 */
typedef struct HuffNode
{
	int freq;
	struct HuffNode *left, *right;
} huff_t;

/**
 * main - Demonstrates base Huffman tree structure
 * Return: Always 0
 */
int main(void)
{
	huff_t *root = malloc(sizeof(huff_t));

	if (root)
	{
		root->freq = 100;
		root->left = root->right = NULL;
		printf("Huffman root frequency: %d\n", root->freq);
		free(root);
	}
	return (0);
}
