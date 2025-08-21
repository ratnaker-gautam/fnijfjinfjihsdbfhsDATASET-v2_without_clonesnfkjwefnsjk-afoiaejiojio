//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000
#define MAX_LINKS 10000

typedef struct component {
    int type;
    double value;
    int nodes[2];
} Component;

typedef struct node {
    int index;
    double voltage;
    Component *component;
} Node;

typedef struct link {
    int from_node;
    int to_node;
    Component *component;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(int index) {
    nodes[num_nodes].index = index;
    nodes[num_nodes].voltage = 0;
    nodes[num_nodes].component = NULL;
    num_nodes++;
}

void add_link(int from_node, int to_node, Component *component) {
    links[num_links].from_node = from_node;
    links[num_links].to_node = to_node;
    links[num_links].component = component;
    num_links++;
}

void simulate() {
    for (int i = 0; i < num_nodes; i++) {
        Node *node = &nodes[i];
        node->voltage = 0;
        for (int j = 0; j < num_links; j++) {
            Link *link = &links[j];
            if (link->from_node == i) {
                Component *component = link->component;
                node->voltage += component->value * (links[j].to_node - i);
            }
        }
    }
}

int main() {
    add_node(0);
    add_node(1);
    add_link(0, 1, &(Component){.type = 1,.value = 10});
    add_node(2);
    add_link(1, 2, &(Component){.type = 2,.value = 20});
    add_link(2, 0, &(Component){.type = 3,.value = 30});
    simulate();
    printf("Node 0 voltage: %lf\n", nodes[0].voltage);
    printf("Node 1 voltage: %lf\n", nodes[1].voltage);
    printf("Node 2 voltage: %lf\n", nodes[2].voltage);
    return 0;
}