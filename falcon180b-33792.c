//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: immersive
#include <stdio.h>

#define MAX_NODES 100
#define MAX_EDGES 200

// Node structure definition
struct node {
    int index;
    double voltage;
    double current;
};

// Edge structure definition
struct edge {
    int from_node;
    int to_node;
    double resistance;
};

// Graph representation using adjacency list
struct node nodes[MAX_NODES];
struct edge edges[MAX_EDGES];
int num_nodes, num_edges;

// Function to add a node to the graph
void add_node(int index, double voltage) {
    nodes[index].index = index;
    nodes[index].voltage = voltage;
    nodes[index].current = 0;
}

// Function to add an edge between two nodes
void add_edge(int from_index, int to_index, double resistance) {
    edges[num_edges].from_node = from_index;
    edges[num_edges].to_node = to_index;
    edges[num_edges].resistance = resistance;
    num_edges++;
}

// Function to simulate the circuit for a given time step
void simulate(double dt) {
    for (int i = 0; i < num_nodes; i++) {
        double sum_current = 0;
        for (int j = 0; j < num_edges; j++) {
            if (edges[j].from_node == i) {
                sum_current += (nodes[edges[j].to_node].voltage - nodes[i].voltage) / edges[j].resistance;
            }
        }
        nodes[i].current = sum_current;
    }
}

// Function to print the current voltage and current of each node
void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: Voltage = %lf, Current = %lf\n", nodes[i].index, nodes[i].voltage, nodes[i].current);
    }
}

int main() {
    // Initialize the graph with 3 nodes and 2 edges
    num_nodes = 3;
    num_edges = 2;
    add_node(0, 5);
    add_node(1, 0);
    add_node(2, 10);
    add_edge(0, 1, 100);
    add_edge(1, 2, 200);

    // Simulate the circuit for 10 time steps
    for (int i = 0; i < 10; i++) {
        simulate(0.1);
        print_nodes();
    }

    return 0;
}