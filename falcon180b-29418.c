//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000

typedef struct node {
    char name[20];
    int connected[MAX_COMPONENTS];
    int num_connected;
} Node;

typedef struct component {
    char name[20];
    int num_nodes;
    Node *nodes;
} Component;

void add_node(Node *nodes, int num_nodes, char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (nodes[i].num_connected == 0) {
            strcpy(nodes[i].name, name);
            nodes[i].num_connected = 1;
            break;
        }
    }
}

void add_connection(Node *nodes, int num_nodes, int node1, int node2) {
    nodes[node1].connected[nodes[node1].num_connected] = node2;
    nodes[node2].connected[nodes[node2].num_connected] = node1;
    nodes[node1].num_connected++;
    nodes[node2].num_connected++;
}

void print_nodes(Node *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("%s\n", nodes[i].name);
    }
}

void print_connections(Node *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("%s is connected to:\n", nodes[i].name);
        for (int j = 0; j < nodes[i].num_connected; j++) {
            printf("%s\n", nodes[nodes[i].connected[j]].name);
        }
    }
}

int main() {
    Component circuit;
    strcpy(circuit.name, "Surreal Circuit");
    circuit.num_nodes = 0;
    circuit.nodes = (Node *) malloc(MAX_NODES * sizeof(Node));

    Node *nodes = circuit.nodes;

    add_node(nodes, circuit.num_nodes, "Resistor");
    add_node(nodes, circuit.num_nodes, "Capacitor");
    add_node(nodes, circuit.num_nodes, "Inductor");

    add_connection(nodes, circuit.num_nodes, 0, 1);
    add_connection(nodes, circuit.num_nodes, 1, 2);

    print_nodes(nodes, circuit.num_nodes);
    print_connections(nodes, circuit.num_nodes);

    free(circuit.nodes);
    return 0;
}