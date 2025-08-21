//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    char name[10];
    int id;
    bool visited;
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int source, int destination, int weight) {
    edges[num_edges].source = source;
    edges[num_edges].destination = destination;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%s (%d)\n", nodes[i].name, nodes[i].id);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("(%d, %d, %d)\n", edges[i].source, edges[i].destination, edges[i].weight);
    }
}

void dfs(int node_id) {
    nodes[node_id].visited = true;
    printf("%s visited\n", nodes[node_id].name);
    for (int i = 0; i < num_edges; i++) {
        if (edges[i].source == node_id) {
            dfs(edges[i].destination);
        }
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(0, 1, 5);
    add_edge(0, 2, 2);
    add_edge(1, 2, 3);
    add_edge(2, 3, 4);
    add_edge(2, 0, 1);
    add_edge(2, 1, 2);
    add_edge(2, 3, 3);
    add_edge(3, 0, 4);
    add_edge(3, 1, 1);
    add_edge(3, 2, 3);

    print_nodes();
    print_edges();

    dfs(0);

    return 0;
}