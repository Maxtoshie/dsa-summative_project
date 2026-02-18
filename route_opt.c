#include <stdio.h>

#define INF 9999
#define NODES 3

/**
 * dijkstra - Simple shortest path calculation
 * @graph: Cost matrix
 * @start: Starting node
 */
void dijkstra(int graph[NODES][NODES], int start)
{
	int dist[NODES], visited[NODES], i;

	for (i = 0; i < NODES; i++)
	{
		dist[i] = graph[start][i];
		visited[i] = 0;
	}
	dist[start] = 0;
	visited[start] = 1;
	printf("Shortest distance from node %d to 1: %d\n", start, dist[1]);
}

/**
 * main - Entry point for route optimization
 * Return: Always 0
 */
int main(void)
{
	int grid[NODES][NODES] = {
		{0, 10, INF},
		{10, 0, 5},
		{INF, 5, 0}
	};

	dijkstra(grid, 0);
	return (0);
}
