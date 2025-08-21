//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000

typedef struct {
    double value;
    int node1;
    int node2;
} Component;

typedef struct {
    double value;
    int node;
} Node;

Node nodes[MAX_NODES];
Component components[MAX_COMPONENTS];

int num_nodes = 0;
int num_components = 0;

void add_node(double value, int node_num) {
    nodes[num_nodes].value = value;
    nodes[num_nodes].node = node_num;
    num_nodes++;
}

void add_component(double value, int node1, int node2) {
    components[num_components].value = value;
    components[num_components].node1 = node1;
    components[num_components].node2 = node2;
    num_components++;
}

void simulate() {
    for (int i = 0; i < num_nodes; i++) {
        nodes[i].value = 0;
    }

    for (int i = 0; i < num_components; i++) {
        int node1 = components[i].node1;
        int node2 = components[i].node2;
        double value = components[i].value;

        nodes[node1].value += value;
        nodes[node2].value -= value;
    }
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %f\n", i, nodes[i].value);
    }
}

int main() {
    add_node(5, 0);
    add_node(0, 1);
    add_node(10, 2);

    add_component(1, 0, 1);
    add_component(2, 1, 2);

    simulate();
    print_nodes();

    return 0;
}