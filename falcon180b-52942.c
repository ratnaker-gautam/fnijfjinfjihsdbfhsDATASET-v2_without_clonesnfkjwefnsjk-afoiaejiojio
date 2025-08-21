//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct node {
    int id;
    int degree;
    struct edge *edges;
} Node;

typedef struct edge {
    int id;
    int weight;
    struct node *src;
    struct node *dest;
} Edge;

Node *nodes;
Edge *edges;

int num_nodes = 0;
int num_edges = 0;

void init() {
    nodes = (Node *)malloc(MAX_NODES * sizeof(Node));
    edges = (Edge *)malloc(MAX_EDGES * sizeof(Edge));
}

void destroy() {
    free(nodes);
    free(edges);
}

void add_node() {
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    num_edges++;
}

void print_graph() {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        printf("%d: ", i);
        for (j = 0; j < nodes[i].degree; j++) {
            printf("%d ", nodes[i].edges[j].dest->id);
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init();
    for (i = 0; i < 10; i++) {
        add_node();
    }
    for (i = 0; i < num_nodes; i++) {
        nodes[i].degree = rand() % 10 + 1;
        nodes[i].edges = (Edge *)malloc(nodes[i].degree * sizeof(Edge));
    }
    for (i = 0; i < num_nodes; i++) {
        for (j = 0; j < nodes[i].degree; j++) {
            int dest_id = rand() % num_nodes;
            while (dest_id == i) {
                dest_id = rand() % num_nodes;
            }
            add_edge(i, dest_id, rand() % 100 + 1);
            nodes[i].edges[j].dest = &nodes[dest_id];
        }
    }
    print_graph();
    destroy();
    return 0;
}