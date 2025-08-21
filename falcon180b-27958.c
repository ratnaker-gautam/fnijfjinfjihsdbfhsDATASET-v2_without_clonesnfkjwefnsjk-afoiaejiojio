//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 200
#define MAX_EDGES 400

typedef struct {
    int value;
    int node1;
    int node2;
} Edge;

typedef struct {
    char name[20];
    int node;
} Component;

Edge edges[MAX_EDGES];
Component components[MAX_COMPONENTS];
int num_edges, num_components;

void add_edge(int value, int node1, int node2) {
    Edge e = {value, node1, node2};
    edges[num_edges++] = e;
}

void add_component(char* name, int node) {
    Component c = {name, node};
    components[num_components++] = c;
}

int find_component(char* name) {
    for (int i = 0; i < num_components; i++) {
        if (strcmp(components[i].name, name) == 0) {
            return components[i].node;
        }
    }
    return -1;
}

void print_components() {
    for (int i = 0; i < num_components; i++) {
        printf("%s: %d\n", components[i].name, components[i].node);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("%d (%d, %d)\n", edges[i].value, edges[i].node1, edges[i].node2);
    }
}

int main() {
    int num_nodes = 0;

    // Add edges
    add_edge(1, 0, 1);
    add_edge(2, 1, 2);
    add_edge(3, 2, 3);
    add_edge(4, 0, 2);
    add_edge(5, 1, 3);

    // Add components
    add_component("VCC", 0);
    add_component("GND", 3);

    // Print components and edges
    print_components();
    print_edges();

    return 0;
}