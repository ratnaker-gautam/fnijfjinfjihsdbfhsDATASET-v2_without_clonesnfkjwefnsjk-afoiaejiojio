//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NODES 10
#define EDGES 20
#define INIT_CAP 10
#define MAX_CAP 100

typedef struct node {
    int id;
    int degree; // number of edges connected to this node
    struct node *adj[MAX_CAP]; // adjacency list
} Node;

typedef struct graph {
    Node nodes[NODES];
} Graph;

void init_graph(Graph *g) {
    for (int i = 0; i < NODES; i++) {
        g->nodes[i].id = i;
        g->nodes[i].degree = 0;
        for (int j = 0; j < MAX_CAP; j++) {
            g->nodes[i].adj[j] = NULL;
        }
    }
}

int add_edge(Graph *g, int u, int v) {
    Node *node1 = &g->nodes[u];
    Node *node2 = &g->nodes[v];

    if (node1->degree >= MAX_CAP || node2->degree >= MAX_CAP) {
        return -1; // no space to add edge
    }

    node1->degree++;
    node2->degree++;

    node1->adj[node1->degree - 1] = node2;
    node2->adj[node2->degree - 1] = node1;

    return 0;
}

int main() {
    srand(time(NULL));

    Graph g;
    init_graph(&g);

    for (int i = 0; i < EDGES; i++) {
        int u = rand() % NODES;
        int v = rand() % NODES;
        while (u == v) {
            v = rand() % NODES;
        }
        add_edge(&g, u, v);
    }

    return 0;
}