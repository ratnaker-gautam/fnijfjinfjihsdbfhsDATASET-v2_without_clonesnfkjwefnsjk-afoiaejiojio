//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 500
#define NODE_SIZE 20
#define EDGE_SIZE 10

typedef struct {
    int id;
    char name[NODE_SIZE];
    int x, y;
    int degree;
} Node;

typedef struct {
    int id;
    int from;
    int to;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;
int max_degree = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    strncpy(nodes[num_nodes].name, name, NODE_SIZE);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].x = rand() % 100;
    nodes[num_nodes].y = rand() % 100;
    nodes[num_nodes].degree = 0;
    num_nodes++;
}

void add_edge(int from, int to) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        return;
    }
    edges[num_edges].id = num_edges;
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    nodes[from].degree++;
    nodes[to].degree++;
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s (%d,%d) [Degree: %d]\n", i, nodes[i].name, nodes[i].x, nodes[i].y, nodes[i].degree);
    }
    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d,%d)\n", i, edges[i].from, edges[i].to);
    }
}

int main() {
    srand(time(NULL));
    add_node("Alice");
    add_node("Bob");
    add_node("Charlie");
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 0);
    print_graph();
    return 0;
}