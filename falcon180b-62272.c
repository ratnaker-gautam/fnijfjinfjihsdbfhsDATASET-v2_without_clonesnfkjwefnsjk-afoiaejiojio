//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct node {
    char name[20];
    int id;
    bool visited;
} Node;

typedef struct edge {
    Node* from;
    Node* to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes;
int num_edges;

void init() {
    num_nodes = 0;
    num_edges = 0;
}

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int from_id, int to_id, int weight) {
    Node* from = &nodes[from_id];
    Node* to = &nodes[to_id];
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void dfs(Node* node) {
    node->visited = true;
    printf("%s ", node->name);
    for (int i = 0; i < num_edges; i++) {
        if (edges[i].from == node &&!edges[i].to->visited) {
            dfs(edges[i].to);
        }
    }
}

int main() {
    init();
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(0, 1, 5);
    add_edge(0, 2, 3);
    add_edge(1, 2, 1);
    add_edge(2, 3, 7);
    dfs(&nodes[0]);
    return 0;
}