//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_ELEMENTS 1000

typedef struct {
    int node1;
    int node2;
    double resistance;
} Element;

typedef struct {
    double voltage;
    double current;
} Node;

Node nodes[MAX_NODES];
Element elements[MAX_ELEMENTS];
int num_nodes;
int num_elements;

void connect_nodes(int n1, int n2, double r) {
    elements[num_elements].node1 = n1;
    elements[num_elements].node2 = n2;
    elements[num_elements].resistance = r;
    num_elements++;
}

void set_node_voltage(int n, double v) {
    nodes[n].voltage = v;
}

void set_node_current(int n, double i) {
    nodes[n].current = i;
}

double get_node_voltage(int n) {
    return nodes[n].voltage;
}

double get_node_current(int n) {
    return nodes[n].current;
}

double calculate_current(Element e, double v1, double v2) {
    return (v1 - v2) / e.resistance;
}

void update_voltages() {
    for (int i = 0; i < num_nodes; i++) {
        double sum = 0;
        for (int j = 0; j < num_elements; j++) {
            if (elements[j].node1 == i || elements[j].node2 == i) {
                sum += calculate_current(elements[j], get_node_voltage(elements[j].node1), get_node_voltage(elements[j].node2));
            }
        }
        set_node_voltage(i, sum);
    }
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: Voltage = %.2f, Current = %.2f\n", i, get_node_voltage(i), get_node_current(i));
    }
}

int main() {
    num_nodes = 3;
    num_elements = 2;

    connect_nodes(0, 1, 100);
    connect_nodes(1, 2, 200);

    set_node_voltage(0, 12);
    set_node_voltage(1, 0);
    set_node_voltage(2, 0);

    for (int i = 0; i < 10; i++) {
        update_voltages();
        print_nodes();
    }

    return 0;
}