#include <stdio.h>

#define MAX_USERS 5

/**
 * print_matrix - Prints the adjacency matrix
 * @matrix: 2D array representing connections
 */
void print_matrix(int matrix[MAX_USERS][MAX_USERS])
{
	int i, j;

	for (i = 0; i < MAX_USERS; i++)
	{
		for (j = 0; j < MAX_USERS; j++)
		{
			printf("%d ", matrix[i][j]);
		}
		printf("\n");
	}
}

/**
 * main - Initializes a social network graph
 * Return: Always 0
 */
int main(void)
{
	int social_net[MAX_USERS][MAX_USERS] = {0};

	/* Connect User 0 and User 1 */
	social_net[0][1] = 1;
	social_net[1][0] = 1;
	printf("Social Network Adjacency Matrix:\n");
	print_matrix(social_net);
	return (0);
}
