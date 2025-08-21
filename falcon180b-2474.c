//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000
#define MAX_LINKS 10000
#define MAX_STEPS 100000

typedef struct {
    double value;
    int connected_components[MAX_COMPONENTS];
    int num_connected_components;
} Node;

typedef struct {
    double value;
    int start_node;
    int end_node;
} Link;

typedef struct {
    double value;
    int num_nodes;
    int num_links;
    int num_connected_components;
} Circuit;

int num_nodes, num_links, num_connected_components;
Node nodes[MAX_NODES];
Link links[MAX_LINKS];
Circuit circuit;

void add_node(int index, double value) {
    nodes[index].value = value;
    nodes[index].num_connected_components = 0;
}

void add_link(int start_index, int end_index, double value) {
    links[num_links].value = value;
    links[num_links].start_node = start_index;
    links[num_links].end_node = end_index;
    num_links++;
}

void add_connected_component(int node_index, int component_index) {
    nodes[node_index].connected_components[nodes[node_index].num_connected_components++] = component_index;
}

void merge_connected_components(int a, int b) {
    for (int i = 0; i < num_nodes; i++) {
        if (nodes[i].connected_components[0] == a) {
            nodes[i].connected_components[0] = b;
        }
    }
}

void simulate_circuit(int num_steps) {
    for (int i = 0; i < num_steps; i++) {
        for (int j = 0; j < num_nodes; j++) {
            double sum = 0.0;
            for (int k = 0; k < nodes[j].num_connected_components; k++) {
                int component_index = nodes[j].connected_components[k];
                for (int l = 0; l < circuit.num_nodes; l++) {
                    if (nodes[l].connected_components[0] == component_index) {
                        sum += nodes[l].value;
                    }
                }
            }
            nodes[j].value = sum / circuit.num_nodes;
        }
    }
}

int main() {
    add_node(0, 1.0);
    add_node(1, 2.0);
    add_node(2, 3.0);
    add_node(3, 4.0);
    add_link(0, 1, 1.0);
    add_link(1, 2, 2.0);
    add_link(2, 3, 3.0);
    add_connected_component(0, 0);
    add_connected_component(1, 0);
    add_connected_component(2, 1);
    add_connected_component(3, 1);
    circuit.num_nodes = num_nodes;
    circuit.num_links = num_links;
    circuit.num_connected_components = num_connected_components;
    simulate_circuit(MAX_STEPS);
    for (int i = 0; i < num_nodes; i++) {
        printf("%f\n", nodes[i].value);
    }
    return 0;
}