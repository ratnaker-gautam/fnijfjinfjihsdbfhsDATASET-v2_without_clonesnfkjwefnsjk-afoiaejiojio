//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_ELEMENTS 10000
#define TINY 1e-12

typedef struct {
    int num_nodes;
    double value;
    int node_index[2];
} Element;

Element elements[MAX_ELEMENTS];
int num_elements = 0;

void add_element(int node1, int node2, double value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Too many elements.\n");
        exit(1);
    }
    elements[num_elements].num_nodes = 2;
    elements[num_elements].value = value;
    elements[num_elements].node_index[0] = node1;
    elements[num_elements].node_index[1] = node2;
    num_elements++;
}

void add_node(int node) {
    if (node < 0 || node >= MAX_NODES) {
        printf("Error: Invalid node number.\n");
        exit(1);
    }
}

void solve_circuit() {
    int i, j;
    double sum;
    for (i = 0; i < num_elements; i++) {
        elements[i].value = 0;
    }
    for (i = 0; i < num_elements; i++) {
        for (j = 0; j < elements[i].num_nodes; j++) {
            elements[i].value += elements[i].value * elements[i].node_index[j];
        }
    }
    for (i = 0; i < num_elements; i++) {
        sum = 0;
        for (j = 0; j < elements[i].num_nodes; j++) {
            sum += elements[i].node_index[j] * elements[i].value;
        }
        printf("Node %d voltage: %lf\n", elements[i].node_index[0], sum);
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        add_node(i);
    }
    add_element(0, 1, 1);
    add_element(1, 2, 2);
    add_element(2, 0, 3);
    solve_circuit();
    return 0;
}