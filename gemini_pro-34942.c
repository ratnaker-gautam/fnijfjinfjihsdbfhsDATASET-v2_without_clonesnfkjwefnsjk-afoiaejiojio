//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 1000

typedef struct {
    int num_nodes;
    int num_connections;
    int connections[MAX_CONNECTIONS][2];
    bool values[MAX_NODES];
} circuit;

void init_circuit(circuit *c) {
    c->num_nodes = 0;
    c->num_connections = 0;
}

void add_node(circuit *c) {
    if (c->num_nodes < MAX_NODES) {
        c->values[c->num_nodes] = false;
        c->num_nodes++;
    } else {
        printf("Error: too many nodes\n");
    }
}

void add_connection(circuit *c, int node1, int node2) {
    if (c->num_connections < MAX_CONNECTIONS) {
        c->connections[c->num_connections][0] = node1;
        c->connections[c->num_connections][1] = node2;
        c->num_connections++;
    } else {
        printf("Error: too many connections\n");
    }
}

void set_value(circuit *c, int node, bool value) {
    if (node < c->num_nodes) {
        c->values[node] = value;
    } else {
        printf("Error: node does not exist\n");
    }
}

bool get_value(circuit *c, int node) {
    if (node < c->num_nodes) {
        return c->values[node];
    } else {
        printf("Error: node does not exist\n");
        return false;
    }
}

void simulate(circuit *c) {
    int i, j;
    bool changed;
    do {
        changed = false;
        for (i = 0; i < c->num_nodes; i++) {
            bool new_value = false;
            for (j = 0; j < c->num_connections; j++) {
                if (c->connections[j][1] == i) {
                    new_value |= c->values[c->connections[j][0]];
                }
            }
            if (new_value != c->values[i]) {
                c->values[i] = new_value;
                changed = true;
            }
        }
    } while (changed);
}

void print_circuit(circuit *c) {
    int i, j;
    printf("Circuit:\n");
    printf("  Nodes: %d\n", c->num_nodes);
    printf("  Connections: %d\n", c->num_connections);
    for (i = 0; i < c->num_nodes; i++) {
        printf("  Node %d: %d\n", i, c->values[i]);
    }
    for (i = 0; i < c->num_connections; i++) {
        printf("  Connection %d: %d -> %d\n", i, c->connections[i][0], c->connections[i][1]);
    }
}

int main() {
    circuit c;
    init_circuit(&c);
    add_node(&c);
    add_node(&c);
    add_node(&c);
    add_connection(&c, 0, 1);
    add_connection(&c, 1, 2);
    set_value(&c, 0, true);
    simulate(&c);
    print_circuit(&c);
    return 0;
}