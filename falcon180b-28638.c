//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define V 9
#define INF INT_MAX

int dist[V][V];
int parent[V][V];

void floydWarshall(int graph[V][V]) 
{
    for (int k = 0; k < V; k++) 
        for (int i = 0; i < V; i++) 
            for (int j = 0; j < V; j++) {
                if (graph[i][k]!= INF && graph[k][j]!= INF &&
                    graph[i][j] > graph[i][k] + graph[k][j]) {
                    graph[i][j] = graph[i][k] + graph[k][j];
                    parent[i][j] = k;
                }
            }
}

void printSolution(int dist[], int n) 
{
    printf("\nVertex\t Distance from Source\n");
    for (int i = 0; i < n; i++) {
        printf("%d \t\t %d\n", i, dist[i]);
    }
}

int main() 
{
    int graph[V][V] = { { 0, 4, INF, 0, 0, 0, 0, 8, 0 },
                        { INF, 0, 8, INF, 0, 0, 0, 11, 0 },
                        { INF, 1, 0, INF, 0, 1, 0, 0, 2 },
                        { 0, INF, INF, 0, 0, 4, 0, 1, 0 },
                        { 0, 8, 2, INF, 0, 0, 2, 1, 6 },
                        { 0, 0, 0, 0, 0, 0, 0, 7, 9 },
                        { 0, 0, 0, 4, 0, 0, 1, 0, 0 },
                        { INF, 7, 1, 1, 2, 1, 7, 0, 4 },
                        { 0, 0, 6, 9, 0, 0, 0, 4, 0 } };

    int source = 0;

    floydWarshall(graph);

    printf("\nShortest distances from %d to all other vertices:\n", source);
    for (int i = 0; i < V; i++) {
        if (i!= source)
            printf("%d -> %d : %d\n", source, i, dist[source][i]);
    }

    printSolution(dist[source], V);

    return 0;
}