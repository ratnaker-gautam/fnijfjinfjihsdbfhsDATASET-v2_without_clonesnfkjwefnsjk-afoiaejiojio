//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int id;
    char name[50];
    int degree;
} Node;

typedef struct {
    int from;
    int to;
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

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("%d %d %d\n", edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_node("E");
    add_node("F");
    add_node("G");
    add_node("H");
    add_node("I");
    add_node("J");

    add_edge(0, 1, 5);
    add_edge(0, 2, 10);
    add_edge(0, 3, 15);
    add_edge(0, 4, 20);
    add_edge(1, 2, 5);
    add_edge(1, 3, 10);
    add_edge(1, 4, 15);
    add_edge(2, 3, 5);
    add_edge(2, 4, 10);
    add_edge(3, 4, 5);

    print_nodes();
    print_edges();

    return 0;
}