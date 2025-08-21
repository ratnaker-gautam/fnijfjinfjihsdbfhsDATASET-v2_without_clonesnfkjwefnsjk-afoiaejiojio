//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    char name[20];
    int id;
    int degree;
    int visited;
} node;

typedef struct {
    int src;
    int dest;
    int weight;
} edge;

node nodes[MAX_NODES];
edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char *name, int id) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = id;
    nodes[num_nodes].degree = 0;
    nodes[num_nodes].visited = 0;
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        exit(1);
    }
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void bfs(int src) {
    int q[MAX_NODES], front = 0, rear = 0;
    int visited[MAX_NODES];
    memset(visited, 0, sizeof(visited));
    q[rear++] = src;
    visited[src] = 1;
    while (front < rear) {
        int u = q[front++];
        printf("%d ", u);
        for (int i = 0; i < num_edges; i++) {
            if (edges[i].src == u &&!visited[edges[i].dest]) {
                visited[edges[i].dest] = 1;
                q[rear++] = edges[i].dest;
            }
        }
    }
}

int main() {
    int i;

    add_node("Node 1", 1);
    add_node("Node 2", 2);
    add_node("Node 3", 3);
    add_node("Node 4", 4);
    add_node("Node 5", 5);

    add_edge(1, 2, 5);
    add_edge(2, 3, 3);
    add_edge(3, 4, 2);
    add_edge(4, 5, 1);

    printf("BFS traversal starting from node 1:\n");
    bfs(1);

    return 0;
}