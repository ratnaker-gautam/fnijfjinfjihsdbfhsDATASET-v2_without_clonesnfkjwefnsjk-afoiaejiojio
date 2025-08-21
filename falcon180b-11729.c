//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 1000 // Maximum number of components allowed
#define MAX_NODES 10000 // Maximum number of nodes allowed

typedef struct {
    int num; // Component number
    double value; // Component value
} Component;

typedef struct {
    int num; // Node number
    double voltage; // Node voltage
} Node;

typedef struct {
    int num; // Component number
    int node1; // Node 1
    int node2; // Node 2
    double value; // Component value
} Connection;

Component components[MAX_COMPONENTS];
Node nodes[MAX_NODES];
Connection connections[MAX_COMPONENTS];

int num_components = 0;
int num_nodes = 0;
int num_connections = 0;

void add_component(int num, double value) {
    components[num_components].num = num;
    components[num_components].value = value;
    num_components++;
}

void add_node(int num) {
    nodes[num_nodes].num = num;
    nodes[num_nodes].voltage = 0.0;
    num_nodes++;
}

void add_connection(int num, int node1, int node2, double value) {
    connections[num_connections].num = num;
    connections[num_connections].node1 = node1;
    connections[num_connections].node2 = node2;
    connections[num_connections].value = value;
    num_connections++;
}

void simulate() {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        nodes[i].voltage = 0.0;
    }
    for (i = 0; i < num_components; i++) {
        for (j = 0; j < num_nodes; j++) {
            if (connections[i].node1 == j || connections[i].node2 == j) {
                nodes[j].voltage += connections[i].value;
            }
        }
    }
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        add_component(i, i * 10.0);
    }
    for (i = 0; i < 20; i++) {
        add_node(i);
    }
    for (i = 0; i < 30; i++) {
        add_connection(i, i % 10, (i + 1) % 10, 1.0);
    }
    simulate();
    for (i = 0; i < num_nodes; i++) {
        printf("Node %d: %f\n", nodes[i].num, nodes[i].voltage);
    }
    return 0;
}