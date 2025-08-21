//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000
#define MAX_LINKS 2000
#define PI 3.14159265358979323846

typedef struct {
    char *name;
    int node1;
    int node2;
    double value;
} component_t;

typedef struct {
    char *name;
    int node;
    double value;
} node_t;

typedef struct {
    int from;
    int to;
    component_t *component;
} link_t;

component_t components[MAX_COMPONENTS];
node_t nodes[MAX_NODES];
link_t links[MAX_LINKS];

int num_components;
int num_nodes;
int num_links;

void add_component(char *name, int node1, int node2, double value) {
    components[num_components].name = name;
    components[num_components].node1 = node1;
    components[num_components].node2 = node2;
    components[num_components].value = value;
    num_components++;
}

void add_node(char *name, double value) {
    nodes[num_nodes].name = name;
    nodes[num_nodes].value = value;
    num_nodes++;
}

void add_link(int from, int to, component_t *component) {
    links[num_links].from = from;
    links[num_links].to = to;
    links[num_links].component = component;
    num_links++;
}

double calculate_circuit(int start_node, int end_node) {
    double result = 0.0;
    int current_node = start_node;
    while (current_node!= end_node) {
        for (int i = 0; i < num_links; i++) {
            if (links[i].from == current_node && links[i].to == end_node) {
                result += links[i].component->value * (nodes[current_node].value - nodes[end_node].value);
                break;
            }
        }
        current_node = end_node;
    }
    return result;
}

int main() {
    add_component("R", 1, 2, 100.0);
    add_component("L", 2, 3, 0.1);
    add_component("C", 3, 4, 1.0);
    add_node("V1", 5.0);
    add_node("V2", 0.0);
    add_link(1, 2, &components[0]);
    add_link(2, 3, &components[1]);
    add_link(3, 4, &components[2]);
    add_link(4, 1, &components[2]);
    add_link(1, 5, NULL);
    add_link(4, 6, NULL);
    printf("Circuit voltage: %.2f\n", calculate_circuit(1, 6));
    return 0;
}