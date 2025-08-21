//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: brave
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

#define INF INT_MAX
#define V 4
#define E 6

int graph[V][V];
int dist[V];
int parent[V];
int visited[V];

void dijkstra(int start)
{
    int u, v, i, min_dist;

    for (i=0; i<V; i++)
        dist[i] = INF, visited[i] = 0;

    dist[start] = 0;

    for (i=0; i<V-1; i++)
    {
        min_dist = INF;
        u = -1;

        for (int j=0; j<V; j++)
        {
            if (!visited[j] && dist[j] <= min_dist)
            {
                min_dist = dist[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (int v=0; v<V; v++)
        {
            if (!visited[v] && graph[u][v] && dist[u]!= INF && dist[u]+graph[u][v] < dist[v])
                dist[v] = dist[u]+graph[u][v];
        }
    }
}

void print_solution(int n)
{
    printf("Vertex\t Distance from Source\n");
    for (int i=0; i<V; i++)
    {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main()
{
    int graph[V][V] = { { 0, 4, 0, 0, 0, 0, 0, 8 },
                        { 4, 0, 8, 0, 0, 0, 0, 11 },
                        { 0, 8, 0, 7, 0, 4, 0, 0 },
                        { 0, 0, 7, 0, 9, 14, 0, 0 },
                        { 0, 0, 0, 9, 0, 10, 0, 1 },
                        { 0, 0, 4, 14, 10, 0, 2, 0 },
                        { 0, 0, 0, 0, 0, 2, 0, 1 },
                        { 8, 11, 0, 0, 1, 0, 1, 0 } };

    int start = 0;

    dijkstra(start);

    print_solution(V);

    return 0;
}