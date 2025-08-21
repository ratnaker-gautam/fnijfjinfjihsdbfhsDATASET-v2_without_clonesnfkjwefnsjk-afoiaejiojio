//MISTRAL-7B DATASET v1.0 Category: Network Topology Mapper ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100

typedef struct {
    int visited;
    int parent;
} State;

void dfs(int source, int graph[MAX_NODES][MAX_NODES]);
void print_adjacency_matrix(int graph[MAX_NODES][MAX_NODES], int num_nodes);

int main() {
    int num_nodes, source, i, j;

    printf("Enter number of nodes: ");
    scanf("%d", &num_nodes);

    int graph[MAX_NODES][MAX_NODES] = {0};

    printf("Enter edges (u, v):\n");
    for (i = 0; i < num_nodes; i++) {
        for (j = 0; j < num_nodes; j++) {
            int u, v;
            scanf("%d%d", &u, &v);
            if (u != -1 && v != -1) {
                graph[u][v] = 1;
                graph[v][u] = 1;
            }
        }
    }

    printf("Enter source node: ");
    scanf("%d", &source);

    printf("Connected components:\n");
    dfs(source, graph);

    printf("\nAdjacency matrix:\n");
    print_adjacency_matrix(graph, num_nodes);

    return 0;
}

void dfs(int source, int graph[MAX_NODES][MAX_NODES]) {
    State states[MAX_NODES] = {0};

    states[source].visited = true;

    printf("%d -> ", source);

    for (int i = 0; i < MAX_NODES; i++) {
        if (graph[source][i] && !states[i].visited) {
            states[i].parent = source;
            dfs(i, graph);
            printf("%d -> ", i);
        }
    }
}

void print_adjacency_matrix(int graph[MAX_NODES][MAX_NODES], int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}