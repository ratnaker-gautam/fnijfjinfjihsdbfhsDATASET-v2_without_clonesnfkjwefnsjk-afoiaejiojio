//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 4

int graph[V][V];
int visited[V];
int parent[V];

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void dfs(int v, int visited[], int parent[]) {
    visited[v] = 1;
    printf("%d ", v);
    for(int i=0; i<V; i++) {
        if(graph[v][i] == 1 && visited[i] == 0) {
            parent[i] = v;
            dfs(i, visited, parent);
        }
    }
}

int main() {
    int i, j, u, v;
    int visited[V] = {0};
    int parent[V] = {0};
    srand(time(NULL));
    for(i=0; i<V; i++) {
        for(j=0; j<V; j++) {
            if(i == j) {
                graph[i][j] = 0;
            }
            else {
                if(rand() % 2 == 0) {
                    graph[i][j] = 1;
                }
                else {
                    graph[i][j] = 0;
                }
            }
        }
    }
    printf("DFS traversal starting from vertex 0:\n");
    dfs(0, visited, parent);
    printf("\n");
    return 0;
}