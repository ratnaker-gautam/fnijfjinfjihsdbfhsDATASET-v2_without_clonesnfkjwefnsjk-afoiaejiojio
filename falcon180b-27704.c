//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
    int degree;
    bool visited;
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].degree = 0;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    nodes[src].degree++;
    nodes[dest].degree++;
    num_edges++;
}

void dfs(int node_id) {
    Node* node = &nodes[node_id];
    if (node->visited) {
        return;
    }
    node->visited = true;
    printf("%s ", node->name);
    for (int i = 0; i < num_edges; i++) {
        Edge* edge = &edges[i];
        if (edge->src == node_id) {
            printf("%s ", nodes[edge->dest].name);
        }
    }
    printf("\n");
    for (int i = 0; i < num_nodes; i++) {
        if (!nodes[i].visited && edges[i].src == node_id) {
            dfs(i);
        }
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(0, 1, 4);
    add_edge(0, 2, 2);
    add_edge(1, 2, 5);
    add_edge(1, 3, 10);
    add_edge(2, 3, 1);

    printf("Depth First Search:\n");
    for (int i = 0; i < num_nodes; i++) {
        if (!nodes[i].visited) {
            dfs(i);
        }
    }

    return 0;
}