//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_COLORS 10

// Represents a graph node
typedef struct node_t {
    int index;
    int color;
    int num_edges;
    struct node_t *edges[MAX_NODES];
} node_t;

// Represents a directed graph
typedef struct graph_t {
    node_t *nodes;
    int num_nodes;
    int num_edges;
    int *edge_map;
} graph_t;

// Function to create a new graph
graph_t *create_graph(int num_nodes) {
    graph_t *graph = malloc(sizeof(graph_t));
    graph->nodes = calloc(num_nodes, sizeof(node_t));
    graph->num_nodes = num_nodes;
    graph->num_edges = 0;
    graph->edge_map = calloc(MAX_NODES, sizeof(int));
    return graph;
}

// Function to add an edge to the graph
void add_edge(graph_t *graph, int from, int to, int color) {
    node_t *from_node = graph->nodes + from;
    node_t *to_node = graph->nodes + to;

    // Check if the edge already exists
    if (from_node->num_edges == MAX_NODES) {
        printf("Error: Node %d has too many edges\n", from);
        exit(1);
    }

    // Add the edge to the from_node's list of edges
    from_node->edges[from_node->num_edges] = to_node;
    from_node->num_edges++;

    // Add the edge to the to_node's list of edges
    to_node->edges[to_node->num_edges] = from_node;
    to_node->num_edges++;

    // Increment the number of edges in the graph
    graph->num_edges++;

    // Update the edge map
    graph->edge_map[from] = to;
    graph->edge_map[to] = from;
}

// Function to color the graph using the greedy algorithm
void greedy_color(graph_t *graph, int color) {
    int num_colors = 1;
    while (num_colors < graph->num_nodes) {
        num_colors *= 2;
    }

    int colors[MAX_COLORS];
    for (int i = 0; i < graph->num_nodes; i++) {
        colors[i] = color++;
    }

    int edge_color[MAX_NODES];
    int num_uncolored_nodes = graph->num_nodes;

    while (num_uncolored_nodes > 0) {
        int uncolored_node = -1;
        for (int i = 0; i < num_uncolored_nodes; i++) {
            if (colors[i] == INT_MAX) {
                uncolored_node = i;
                break;
            }
        }

        if (uncolored_node == -1) {
            break;
        }

        for (int j = 0; j < graph->num_edges; j++) {
            if (colors[graph->edge_map[uncolored_node]] == INT_MAX) {
                colors[graph->edge_map[uncolored_node]] = colors[uncolored_node];
                num_uncolored_nodes--;
            }
        }
    }
}

int main() {
    int num_nodes = 5;
    graph_t *graph = create_graph(num_nodes);

    // Add some edges
    add_edge(graph, 0, 1, 1);
    add_edge(graph, 1, 2, 2);
    add_edge(graph, 2, 0, 3);
    add_edge(graph, 0, 3, 4);
    add_edge(graph, 3, 4, 5);
    add_edge(graph, 4, 2, 6);

    // Color the graph using the greedy algorithm
    int color = 1;
    greedy_color(graph, color);

    // Print the colored graph
    for (int i = 0; i < num_nodes; i++) {
        node_t *node = graph->nodes + i;
        printf("Node %d: ", i);
        for (int j = 0; j < node->num_edges; j++) {
            node_t *edge_node = node->edges[j];
            printf("(%d, %d)\n", i, edge_node->index);
        }
        printf("Color: %d\n", node->color);
    }

    return 0;
}