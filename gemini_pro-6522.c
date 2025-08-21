//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct node {
    int id;
    bool visited;
    bool output;
} node_t;

typedef struct edge {
    int src;
    int dest;
    bool weight;
} edge_t;

typedef struct circuit {
    node_t nodes[MAX_NODES];
    edge_t edges[MAX_EDGES];
    int num_nodes;
    int num_edges;
} circuit_t;

void circuit_init(circuit_t *circuit) {
    circuit->num_nodes = 0;
    circuit->num_edges = 0;
}

void circuit_add_node(circuit_t *circuit, int id) {
    if (circuit->num_nodes >= MAX_NODES) {
        fprintf(stderr, "Error: Maximum number of nodes reached.\n");
        exit(EXIT_FAILURE);
    }
    circuit->nodes[circuit->num_nodes].id = id;
    circuit->nodes[circuit->num_nodes].visited = false;
    circuit->nodes[circuit->num_nodes].output = false;
    circuit->num_nodes++;
}

void circuit_add_edge(circuit_t *circuit, int src, int dest, bool weight) {
    if (circuit->num_edges >= MAX_EDGES) {
        fprintf(stderr, "Error: Maximum number of edges reached.\n");
        exit(EXIT_FAILURE);
    }
    circuit->edges[circuit->num_edges].src = src;
    circuit->edges[circuit->num_edges].dest = dest;
    circuit->edges[circuit->num_edges].weight = weight;
    circuit->num_edges++;
}

void circuit_print(circuit_t *circuit) {
    int i;
    for (i = 0; i < circuit->num_nodes; i++) {
        printf("Node %d: visited = %d, output = %d\n",
               circuit->nodes[i].id, circuit->nodes[i].visited, circuit->nodes[i].output);
    }
    for (i = 0; i < circuit->num_edges; i++) {
        printf("Edge %d -> %d: weight = %d\n",
               circuit->edges[i].src, circuit->edges[i].dest, circuit->edges[i].weight);
    }
}

void circuit_dfs(circuit_t *circuit, int node) {
    circuit->nodes[node].visited = true;
    int i;
    for (i = 0; i < circuit->num_edges; i++) {
        if (circuit->edges[i].src == node && !circuit->nodes[circuit->edges[i].dest].visited) {
            circuit_dfs(circuit, circuit->edges[i].dest);
        }
    }
}

void circuit_topological_sort(circuit_t *circuit) {
    int i;
    for (i = 0; i < circuit->num_nodes; i++) {
        if (!circuit->nodes[i].visited) {
            circuit_dfs(circuit, i);
        }
    }
    for (i = circuit->num_nodes - 1; i >= 0; i--) {
        if (circuit->nodes[i].visited) {
            printf("%d ", circuit->nodes[i].id);
        }
    }
    printf("\n");
}

int main() {
    circuit_t circuit;
    circuit_init(&circuit);
    circuit_add_node(&circuit, 0);
    circuit_add_node(&circuit, 1);
    circuit_add_node(&circuit, 2);
    circuit_add_edge(&circuit, 0, 1, true);
    circuit_add_edge(&circuit, 1, 2, true);
    circuit_print(&circuit);
    circuit_topological_sort(&circuit);
    return 0;
}