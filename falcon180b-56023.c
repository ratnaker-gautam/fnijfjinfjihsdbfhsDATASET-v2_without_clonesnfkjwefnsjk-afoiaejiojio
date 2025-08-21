//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000

typedef struct {
    int num;
    double value;
} component;

typedef struct {
    int num;
    double value;
} node;

component components[MAX_COMPONENTS];
node nodes[MAX_NODES];

int num_components, num_nodes;

void add_component(int num, double value) {
    if (num_components >= MAX_COMPONENTS) {
        printf("Error: Maximum number of components reached.\n");
        exit(1);
    }
    components[num_components].num = num;
    components[num_components].value = value;
    num_components++;
}

void add_node(int num, double value) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    nodes[num_nodes].num = num;
    nodes[num_nodes].value = value;
    num_nodes++;
}

void connect_nodes(int n1, int n2) {
    int i, j;
    for (i = 0; i < num_components; i++) {
        if (components[i].num == n1) {
            for (j = 0; j < components[i].value; j++) {
                nodes[j].value += nodes[n2].value;
            }
            break;
        }
    }
}

int main() {
    int i, j;
    num_components = 0;
    num_nodes = 0;
    add_component(1, 2);
    add_component(2, 3);
    add_component(3, 4);
    add_node(1, 1);
    add_node(2, 2);
    add_node(3, 3);
    add_node(4, 4);
    connect_nodes(1, 2);
    connect_nodes(2, 3);
    connect_nodes(3, 4);
    for (i = 0; i < num_nodes; i++) {
        printf("%d: %f\n", nodes[i].num, nodes[i].value);
    }
    return 0;
}