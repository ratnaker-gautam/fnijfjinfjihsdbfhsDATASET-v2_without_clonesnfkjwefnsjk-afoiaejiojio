//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define V 5
#define E 8

int graph[V][V];
int parent[V];
int visited[V];
int queue[50];

void create_graph() {
    int i, j, k;
    int count = 0;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }

    for (i = 0; i < E; i++) {
        int u, v;
        u = rand() % V;
        v = rand() % V;
        graph[u][v] = 1;
        graph[v][u] = 1;
        count++;
    }

    printf("Graph created with %d edges\n", count);
}

void bfs(int start) {
    int i, j, k, u, v;
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        u = queue[front++];

        for (i = 0; i < V; i++) {
            v = parent[u];
            if (graph[u][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                queue[rear++] = i;
                parent[i] = u;
            }
        }
    }

    printf("BFS traversal starting from node %d:\n", start);
    for (i = 0; i < V; i++) {
        if (visited[i] == 1) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

int main() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }

    create_graph();

    int source;

    printf("Enter the source node: ");
    scanf("%d", &source);

    bfs(source);

    return 0;
}