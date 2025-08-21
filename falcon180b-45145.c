//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 200
#define MAX_EDGES 400
#define PI 3.14159265358979323846

typedef struct component {
    char name[20];
    double value;
    int pins[4];
} Component;

typedef struct node {
    char name[20];
    double voltage;
    int edges[4];
} Node;

typedef struct edge {
    int node1;
    int node2;
    double resistance;
} Edge;

Component components[MAX_COMPONENTS];
Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_components;
int num_nodes;
int num_edges;

void add_component(char* name, double value, int pin1, int pin2, int pin3, int pin4) {
    strcpy(components[num_components].name, name);
    components[num_components].value = value;
    components[num_components].pins[0] = pin1;
    components[num_components].pins[1] = pin2;
    components[num_components].pins[2] = pin3;
    components[num_components].pins[3] = pin4;
    num_components++;
}

void add_node(char* name, double voltage) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].voltage = voltage;
    num_nodes++;
}

void add_edge(int node1, int node2, double resistance) {
    edges[num_edges].node1 = node1;
    edges[num_edges].node2 = node2;
    edges[num_edges].resistance = resistance;
    num_edges++;
}

void connect_nodes(int node1, int node2) {
    for (int i = 0; i < 4; i++) {
        if (nodes[node1].edges[i] == -1) {
            nodes[node1].edges[i] = node2;
            edges[num_edges - 1].node2 = node1;
            break;
        }
    }
}

double calculate_voltage(int node) {
    double voltage = 0;
    for (int i = 0; i < 4; i++) {
        if (nodes[node].edges[i]!= -1) {
            voltage += calculate_voltage(nodes[node].edges[i]) * (1 / (1 / nodes[node].voltage + 1 / nodes[nodes[node].edges[i]].voltage));
        }
    }
    return voltage;
}

int main() {
    srand(time(NULL));

    add_component("Resistor", 100, 1, 2, -1, -1);
    add_component("Capacitor", 0.1, 1, -1, -1, -1);
    add_component("Inductor", 0.001, 1, -1, -1, -1);

    add_node("VCC", 5);
    add_node("GND", 0);

    connect_nodes(0, 1);
    connect_nodes(1, 2);
    connect_nodes(2, 3);

    double result = calculate_voltage(0);

    printf("The voltage at VCC is %.2f V\n", result);

    return 0;
}