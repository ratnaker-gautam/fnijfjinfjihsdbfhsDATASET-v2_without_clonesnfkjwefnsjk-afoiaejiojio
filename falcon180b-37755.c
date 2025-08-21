//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
    int degree;
    int visited;
} Node;

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

int num_nodes = 0;
Node nodes[MAX_NODES];
int num_edges = 0;
Edge edges[MAX_EDGES];

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].degree = 0;
    nodes[num_nodes].visited = 0;
    num_nodes++;
}

int find_node(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_edge(int u, int v, int weight) {
    Edge edge = {u, v, weight};
    edges[num_edges++] = edge;
    nodes[u].degree++;
    nodes[v].degree++;
}

void dfs(int node) {
    nodes[node].visited = 1;
    printf("%s ", nodes[node].name);
    for (int i = 0; i < num_edges; i++) {
        Edge edge = edges[i];
        if (edge.u == node) {
            if (!nodes[edge.v].visited) {
                dfs(edge.v);
            }
        }
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_node("E");
    add_edge(0, 1, 5);
    add_edge(0, 2, 2);
    add_edge(1, 3, 4);
    add_edge(2, 3, 2);
    add_edge(2, 4, 3);

    printf("Depth First Traversal: ");
    for (int i = 0; i < num_nodes; i++) {
        if (!nodes[i].visited) {
            dfs(i);
        }
    }

    return 0;
}