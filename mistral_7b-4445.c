//MISTRAL-7B DATASET v1.0 Category: Network Topology Mapper ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_NODES 100
#define INF 99999

typedef struct Node {
    int id;
    int visited;
    int parent;
} Node;

void dfs(int graph[][MAX_NODES], int start, Node nodes[MAX_NODES]);
void print_adjacency_matrix(int graph[][MAX_NODES], int num_nodes);

int main() {
    int num_nodes, num_edges, i, j, start;

    printf("Enter number of nodes: ");
    scanf("%d", &num_nodes);

    printf("Enter number of edges: ");
    scanf("%d", &num_edges);

    int graph[MAX_NODES][MAX_NODES] = {0};

    for (i = 0; i < num_edges; i++) {
        int node1, node2;
        printf("Enter edge (%d, %d): ", scanf("%d%d", &node1, &node2), node1, node2);

        graph[node1][node2] = 1;
        graph[node2][node1] = 1;
    }

    Node nodes[num_nodes];

    for (i = 0; i < num_nodes; i++) {
        nodes[i].id = i;
        nodes[i].visited = false;
    }

    printf("Enter starting node: ");
    scanf("%d", &start);

    dfs(graph, start, nodes);

    print_adjacency_matrix(graph, num_nodes);

    return 0;
}

void dfs(int graph[][MAX_NODES], int start, Node nodes[MAX_NODES]) {
    nodes[start].visited = true;

    printf("\n%d is visited", start);

    for (int i = 0; i < MAX_NODES; i++) {
        if (graph[start][i] && !nodes[i].visited) {
            nodes[i].parent = start;
            dfs(graph, i, nodes);
        }
    }
}

void print_adjacency_matrix(int graph[][MAX_NODES], int num_nodes) {
    printf("\nAdjacency Matrix:\n");

    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}