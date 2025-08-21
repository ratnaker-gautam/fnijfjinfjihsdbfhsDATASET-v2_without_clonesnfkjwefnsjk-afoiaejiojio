//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 10

// Define graph structure
typedef struct Graph {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} Graph;

// Initialize graph with given number of vertices
void init_graph(Graph *graph, int num_vertices) {
    graph->num_vertices = num_vertices;

    // Initialize adjacency matrix with zeros
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            graph->adj_matrix[i][j] = 0;
        }
    }
}

// Add edge between two vertices
void add_edge(Graph *graph, int src, int dest) {
    graph->adj_matrix[src][dest] = 1;
    graph->adj_matrix[dest][src] = 1;
}

// Perform Depth First Search (DFS) on given vertex
void dfs_helper(Graph *graph, int vertex, int visited[]) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    for (int neighbor = 0; neighbor < graph->num_vertices; neighbor++) {
        if (graph->adj_matrix[vertex][neighbor] && !visited[neighbor]) {
            dfs_helper(graph, neighbor, visited);
        }
    }
}

// Perform DFS starting from given vertex
void dfs(Graph *graph, int vertex) {
    int visited[MAX_VERTICES] = {0};

    dfs_helper(graph, vertex, visited);
}

// Main function
int main() {
    // Initialize graph with 6 vertices
    Graph graph;
    init_graph(&graph, 6);

    // Add edges
    add_edge(&graph, 0, 1);
    add_edge(&graph, 0, 2);
    add_edge(&graph, 1, 2);
    add_edge(&graph, 1, 3);
    add_edge(&graph, 1, 4);
    add_edge(&graph, 2, 3);
    add_edge(&graph, 3, 4);
    add_edge(&graph, 3, 5);

    // Perform DFS starting from vertex 1
    dfs(&graph, 1);

    return 0;
}