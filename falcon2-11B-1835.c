//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define MAX_NODES 100
#define MAX_EDGES 100
#define MAX_LABEL_LENGTH 20

typedef struct node {
    int id;
    char label[MAX_LABEL_LENGTH];
    struct node **adjacent_nodes;
} node;

typedef struct graph {
    node *nodes[MAX_NODES];
    int num_nodes;
    int num_edges;
    int **edges;
} graph;

void add_node(graph *g, int id, char *label) {
    node *new_node = (node *)malloc(sizeof(node));
    strcpy(new_node->label, label);
    new_node->adjacent_nodes = NULL;
    g->nodes[g->num_nodes] = new_node;
    g->num_nodes++;
}

void add_edge(graph *g, int node1, int node2) {
    g->edges[g->num_edges] = (int *)malloc(sizeof(int) * 2);
    g->edges[g->num_edges][0] = node1;
    g->edges[g->num_edges][1] = node2;
    g->num_edges++;
}

void display_graph(graph *g) {
    for (int i = 0; i < g->num_nodes; i++) {
        printf("%d %s\n", g->nodes[i]->id, g->nodes[i]->label);
        for (int j = 0; j < g->num_edges; j++) {
            if (g->edges[j][0] == i) {
                printf("--> %d\n", g->edges[j][1]);
            }
        }
        printf("\n");
    }
}

int main() {
    graph g;
    srand(time(NULL));

    add_node(&g, 0, "A");
    add_node(&g, 1, "B");
    add_node(&g, 2, "C");
    add_node(&g, 3, "D");

    add_edge(&g, 0, 1);
    add_edge(&g, 0, 2);
    add_edge(&g, 1, 2);
    add_edge(&g, 1, 3);
    add_edge(&g, 2, 3);

    display_graph(&g);

    return 0;
}