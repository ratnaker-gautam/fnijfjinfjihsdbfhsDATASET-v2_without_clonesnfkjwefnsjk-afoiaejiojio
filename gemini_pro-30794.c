//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_COLORS 10

// Graph data structure
typedef struct graph {
    int num_nodes;
    int num_edges;
    int adj_matrix[MAX_NODES][MAX_NODES];
} graph;

// Coloring data structure
typedef struct coloring {
    int colors[MAX_NODES];
    int num_colors;
} coloring;

// Function to initialize a graph
void init_graph(graph *g, int num_nodes, int num_edges) {
    g->num_nodes = num_nodes;
    g->num_edges = num_edges;

    // Initialize adjacency matrix to 0
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            g->adj_matrix[i][j] = 0;
        }
    }
}

// Function to add an edge to a graph
void add_edge(graph *g, int node1, int node2) {
    g->adj_matrix[node1][node2] = 1;
    g->adj_matrix[node2][node1] = 1;
}

// Function to initialize a coloring
void init_coloring(coloring *c, int num_nodes) {
    c->num_colors = 0;

    // Initialize colors to -1
    for (int i = 0; i < num_nodes; i++) {
        c->colors[i] = -1;
    }
}

// Function to check if a coloring is valid
int is_valid_coloring(graph *g, coloring *c) {
    // Iterate over all nodes
    for (int i = 0; i < g->num_nodes; i++) {
        // Iterate over all adjacent nodes
        for (int j = 0; j < g->num_nodes; j++) {
            if (g->adj_matrix[i][j] == 1 && c->colors[i] == c->colors[j]) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to find a valid coloring using backtracking
int graph_coloring(graph *g, coloring *c, int node) {
    // If all nodes have been colored, return success
    if (node == g->num_nodes) {
        return 1;
    }

    // Iterate over all possible colors for the current node
    for (int i = 0; i < MAX_COLORS; i++) {
        // Check if the current color is valid
        c->colors[node] = i;
        if (is_valid_coloring(g, c)) {
            // If the current color is valid, recur for the next node
            if (graph_coloring(g, c, node + 1)) {
                return 1;
            }
        }
    }

    // If no valid color was found, reset the color of the current node and return failure
    c->colors[node] = -1;
    return 0;
}

// Main function
int main() {
    // Create a graph
    graph g;
    init_graph(&g, 4, 5);
    add_edge(&g, 0, 1);
    add_edge(&g, 0, 2);
    add_edge(&g, 1, 2);
    add_edge(&g, 1, 3);
    add_edge(&g, 2, 3);

    // Create a coloring
    coloring c;
    init_coloring(&c, g.num_nodes);

    // Find a valid coloring
    if (graph_coloring(&g, &c, 0)) {
        // Print the coloring
        printf("Valid coloring found:\n");
        for (int i = 0; i < g.num_nodes; i++) {
            printf("Node %d: Color %d\n", i, c.colors[i]);
        }
    } else {
        printf("No valid coloring found.\n");
    }

    return 0;
}