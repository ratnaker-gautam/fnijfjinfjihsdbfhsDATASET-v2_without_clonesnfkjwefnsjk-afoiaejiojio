//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: multivariable
#include<stdio.h>
#include<math.h>
#include<stdlib.h>

#define MAX_NODES 100
#define MAX_LINKS 100

typedef struct node {
    double v; // voltage
    double i; // current
    double p; // power
    int n; // number of links
    struct node *links[MAX_LINKS]; // linked list of nodes
} Node;

typedef struct circuit {
    Node *nodes[MAX_NODES]; // array of nodes
} Circuit;

void init_node(Node *node) {
    node->v = 0;
    node->i = 0;
    node->p = 0;
    node->n = 0;
}

void init_circuit(Circuit *circuit) {
    int i;
    for(i=0; i<MAX_NODES; i++) {
        circuit->nodes[i] = NULL;
    }
}

void connect_nodes(Circuit *circuit, Node *node1, Node *node2) {
    node1->links[node1->n++] = node2;
    node2->links[node2->n++] = node1;
}

void update_node(Node *node) {
    int i;
    double sum_i = 0;
    for(i=0; i<node->n; i++) {
        sum_i += node->links[i]->i;
    }
    node->v = sum_i / node->n;
    node->p = node->v * node->i;
}

void update_circuit(Circuit *circuit) {
    int i;
    for(i=0; i<MAX_NODES; i++) {
        if(circuit->nodes[i]!= NULL) {
            update_node(circuit->nodes[i]);
        }
    }
}

void simulate_circuit(Circuit *circuit) {
    int i;
    double dt = 0.001; // time step
    for(i=0; i<1000; i++) {
        update_circuit(circuit);
        printf("Time: %f\n", i*dt);
        printf("Node 1 voltage: %f\n", circuit->nodes[0]->v);
        printf("Node 1 current: %f\n", circuit->nodes[0]->i);
        printf("Node 1 power: %f\n", circuit->nodes[0]->p);
        printf("Node 2 voltage: %f\n", circuit->nodes[1]->v);
        printf("Node 2 current: %f\n", circuit->nodes[1]->i);
        printf("Node 2 power: %f\n", circuit->nodes[1]->p);
        printf("\n");
    }
}

int main() {
    Circuit circuit;
    init_circuit(&circuit);
    Node *node1 = (Node*)malloc(sizeof(Node));
    Node *node2 = (Node*)malloc(sizeof(Node));
    init_node(node1);
    init_node(node2);
    connect_nodes(&circuit, node1, node2);
    simulate_circuit(&circuit);
    return 0;
}