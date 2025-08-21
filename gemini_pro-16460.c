//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <complex.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_BUFFER_SIZE 1024

typedef struct _node {
    int id;
    int value;
    int in_degree;
    int out_degree;
    int *in_edges;
    int *out_edges;
} node;

typedef struct _edge {
    int id;
    int source;
    int target;
    double weight;
} edge;

typedef struct _circuit {
    int num_nodes;
    int num_edges;
    node *nodes;
    edge *edges;
} circuit;

circuit *create_circuit(int num_nodes, int num_edges) {
    circuit *c = malloc(sizeof(circuit));
    c->num_nodes = num_nodes;
    c->num_edges = num_edges;
    c->nodes = malloc(num_nodes * sizeof(node));
    c->edges = malloc(num_edges * sizeof(edge));
    return c;
}

void destroy_circuit(circuit *c) {
    free(c->nodes);
    free(c->edges);
    free(c);
}

void add_node(circuit *c, int id, int value) {
    node *n = &c->nodes[id];
    n->id = id;
    n->value = value;
    n->in_degree = 0;
    n->out_degree = 0;
    n->in_edges = NULL;
    n->out_edges = NULL;
}

void add_edge(circuit *c, int id, int source, int target, double weight) {
    edge *e = &c->edges[id];
    e->id = id;
    e->source = source;
    e->target = target;
    e->weight = weight;
    c->nodes[source].out_degree++;
    c->nodes[target].in_degree++;
}

void print_circuit(circuit *c) {
    printf("Circuit:\n");
    for (int i = 0; i < c->num_nodes; i++) {
        node *n = &c->nodes[i];
        printf("Node %d: value = %d, in_degree = %d, out_degree = %d\n", n->id, n->value, n->in_degree, n->out_degree);
    }
    for (int i = 0; i < c->num_edges; i++) {
        edge *e = &c->edges[i];
        printf("Edge %d: source = %d, target = %d, weight = %f\n", e->id, e->source, e->target, e->weight);
    }
}

int main() {
    int num_nodes, num_edges;
    printf("Enter the number of nodes: ");
    scanf("%d", &num_nodes);
    printf("Enter the number of edges: ");
    scanf("%d", &num_edges);

    circuit *c = create_circuit(num_nodes, num_edges);

    for (int i = 0; i < num_nodes; i++) {
        int value;
        printf("Enter the value of node %d: ", i);
        scanf("%d", &value);
        add_node(c, i, value);
    }

    for (int i = 0; i < num_edges; i++) {
        int source, target;
        double weight;
        printf("Enter the source, target, and weight of edge %d: ", i);
        scanf("%d %d %lf", &source, &target, &weight);
        add_edge(c, i, source, target, weight);
    }

    print_circuit(c);

    destroy_circuit(c);

    return 0;
}