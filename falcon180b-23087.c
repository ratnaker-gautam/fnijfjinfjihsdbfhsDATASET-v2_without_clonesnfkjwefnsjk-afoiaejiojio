//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_COMPONENTS 1000
#define MAX_NODES 10000

typedef struct {
    int type; // 1 for resistor, 2 for capacitor, 3 for inductor
    double value;
    int node1;
    int node2;
} Component;

typedef struct {
    int node;
    double voltage;
} Node;

Component components[MAX_COMPONENTS];
Node nodes[MAX_NODES];
int num_components;
int num_nodes;

void add_component(int type, double value, int node1, int node2) {
    if (num_components >= MAX_COMPONENTS) {
        printf("Error: Maximum number of components reached.\n");
        exit(1);
    }
    components[num_components].type = type;
    components[num_components].value = value;
    components[num_components].node1 = node1;
    components[num_components].node2 = node2;
    num_components++;
}

void add_node(int node) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    nodes[num_nodes].node = node;
    nodes[num_nodes].voltage = 0.0;
    num_nodes++;
}

void connect_nodes(int node1, int node2) {
    for (int i = 0; i < num_components; i++) {
        if (components[i].node1 == node1 && components[i].node2 == node2) {
            printf("Error: Nodes are already connected.\n");
            exit(1);
        }
    }
    add_component(1, 0.0, node1, node2); // Add a resistor with zero value
}

void calculate_voltages() {
    for (int i = 0; i < num_components; i++) {
        double current = (nodes[components[i].node1].voltage - nodes[components[i].node2].voltage) / components[i].value;
        nodes[components[i].node1].voltage -= current;
        nodes[components[i].node2].voltage += current;
    }
}

int main() {
    add_node(0);
    add_node(1);
    add_node(2);
    connect_nodes(0, 1);
    connect_nodes(1, 2);
    add_component(2, 1.0, 1, 2);
    add_component(3, 1.0, 1, 2);
    calculate_voltages();
    printf("Node 0 voltage: %lf\n", nodes[0].voltage);
    printf("Node 1 voltage: %lf\n", nodes[1].voltage);
    printf("Node 2 voltage: %lf\n", nodes[2].voltage);
    return 0;
}