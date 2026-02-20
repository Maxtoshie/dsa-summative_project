#include <stdio.h>
#include <string.h>
#include <limits.h>

#define N 7
#define INF 99999

char *nodes[N] = {"S1", "S2", "S3", "S4", "S5", "S6", "X"};
int graph[N][N] = {
    {0,8,INF,20,INF,INF,INF},
    {8,0,7,INF,INF,INF,3},
    {INF,7,0,INF,INF,12,INF},
    {20,INF,INF,0,4,INF,INF},
    {INF,INF,INF,4,0,6,5},
    {INF,INF,12,INF,6,0,INF},
    {INF,3,INF,INF,5,INF,0}
};

int get_index(const char *name)
{
    int i;
    for (i = 0; i < N; i++) if (strcmp(nodes[i], name) == 0) return i;
    return -1;
}

void dijkstra(int src, int dest)
{
    int dist[N], prev[N], visited[N];
    int count, u, minv, v, i;
    int path[N], path_len, vv;

    for (i = 0; i < N; i++) {
        dist[i] = INF; prev[i] = -1; visited[i] = 0;
    }
    dist[src] = 0;

    for (count = 0; count < N; count++) {
        u = -1; minv = INF;
        for (i = 0; i < N; i++)
            if (!visited[i] && dist[i] < minv) { minv = dist[i]; u = i; }
        if (u == -1) break;
        visited[u] = 1;
        for (v = 0; v < N; v++) {
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                prev[v] = u;
            }
        }
    }

    if (dist[dest] == INF) { printf("No path.\n"); return; }

    printf("Shortest path: ");
    path_len = 0;
    for (vv = dest; vv != -1; vv = prev[vv])
        path[path_len++] = vv;
    for (i = path_len-1; i >= 0; i--)
        printf("%s%s", nodes[path[i]], i ? " -> " : "\n");
    printf("Total latency: %d\n", dist[dest]);
}

int main(void)
{
    char src[10], dest[10];
    int s, t;

    printf("=== Cloud Data Center Routing Simulator ===\n");
    while (1) {
        printf("\nSource: "); scanf("%s", src);
        printf("Target: "); scanf("%s", dest);
        s = get_index(src); t = get_index(dest);
        if (s == -1 || t == -1) { printf("Unknown server.\n"); continue; }
        dijkstra(s, t);
    }
}
