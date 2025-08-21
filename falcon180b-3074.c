//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_ELEMENTS 10000

typedef struct {
    int node1;
    int node2;
    double value;
    double current;
} Element;

typedef struct {
    double voltage;
    double current;
} Node;

Node nodes[MAX_NODES];
Element elements[MAX_ELEMENTS];
int num_nodes, num_elements;

void add_node(double voltage, double current) {
    num_nodes++;
    nodes[num_nodes - 1].voltage = voltage;
    nodes[num_nodes - 1].current = current;
}

void add_element(int node1, int node2, double value) {
    num_elements++;
    elements[num_elements - 1].node1 = node1;
    elements[num_elements - 1].node2 = node2;
    elements[num_elements - 1].value = value;
}

void connect_nodes(int node1, int node2, double value) {
    add_element(node1, node2, value);
    add_element(node2, node1, value);
}

void set_initial_conditions() {
    for (int i = 0; i < num_nodes; i++) {
        nodes[i].voltage = 0;
        nodes[i].current = 0;
    }
}

void solve_circuit() {
    for (int i = 0; i < num_elements; i++) {
        int node1 = elements[i].node1;
        int node2 = elements[i].node2;
        double value = elements[i].value;

        double delta_voltage = nodes[node2].voltage - nodes[node1].voltage;
        double current = value * delta_voltage;

        nodes[node1].current += current;
        nodes[node2].current -= current;
    }
}

void print_results() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: Voltage = %.4f, Current = %.4f\n", i, nodes[i].voltage, nodes[i].current);
    }
}

int main() {
    add_node(5, 0);
    add_node(0, 0);
    connect_nodes(0, 1, 10);
    connect_nodes(1, 2, 20);
    connect_nodes(2, 0, 30);

    set_initial_conditions();
    solve_circuit();
    print_results();

    return 0;
}