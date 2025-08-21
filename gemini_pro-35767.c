//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Graph structure
typedef struct Graph {
    int num_vertices;
    int num_edges;
    int** adj_matrix;
} Graph;

// Create a new graph with the given number of vertices
Graph* create_graph(int num_vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->num_edges = 0;
    graph->adj_matrix = (int**)malloc(sizeof(int*) * num_vertices);
    for (int i = 0; i < num_vertices; i++) {
        graph->adj_matrix[i] = (int*)malloc(sizeof(int) * num_vertices);
        for (int j = 0; j < num_vertices; j++) {
            graph->adj_matrix[i][j] = 0;
        }
    }
    return graph;
}

// Add an edge to the graph
void add_edge(Graph* graph, int u, int v) {
    graph->adj_matrix[u][v] = 1;
    graph->adj_matrix[v][u] = 1;
    graph->num_edges++;
}

// Check if the graph is connected
bool is_connected(Graph* graph) {
    // Perform a depth-first search to check if all vertices are reachable
    bool visited[graph->num_vertices];
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }
    dfs(graph, 0, visited);
    // Check if all vertices were visited
    for (int i = 0; i < graph->num_vertices; i++) {
        if (!visited[i]) {
            return false;
        }
    }
    return true;
}

// Perform a depth-first search starting from vertex v
void dfs(Graph* graph, int v, bool* visited) {
    visited[v] = true;
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adj_matrix[v][i] && !visited[i]) {
            dfs(graph, i, visited);
        }
    }
}

// Color the graph using the greedy algorithm
int* greedy_coloring(Graph* graph) {
    // Initialize the color array
    int* colors = (int*)malloc(sizeof(int) * graph->num_vertices);
    for (int i = 0; i < graph->num_vertices; i++) {
        colors[i] = -1;
    }
    // Initialize the available colors array
    bool* available_colors = (bool*)malloc(sizeof(bool) * graph->num_vertices);
    for (int i = 0; i < graph->num_vertices; i++) {
        available_colors[i] = true;
    }
    // Assign colors to each vertex
    for (int i = 0; i < graph->num_vertices; i++) {
        // Find the first available color for the vertex
        int color = 0;
        while (!available_colors[color]) {
            color++;
        }
        // Assign the color to the vertex
        colors[i] = color;
        // Mark the color as unavailable for adjacent vertices
        for (int j = 0; j < graph->num_vertices; j++) {
            if (graph->adj_matrix[i][j]) {
                available_colors[color] = false;
            }
        }
    }
    // Return the color array
    return colors;
}

// Print the coloring of the graph
void print_coloring(Graph* graph, int* colors) {
    printf("Vertex  Color\n");
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("%d        %d\n", i, colors[i]);
    }
}

// Free the memory allocated for the graph and the color array
void free_graph(Graph* graph, int* colors) {
    for (int i = 0; i < graph->num_vertices; i++) {
        free(graph->adj_matrix[i]);
    }
    free(graph->adj_matrix);
    free(graph);
    free(colors);
}

// Main function
int main() {
    // Create a graph with 5 vertices
    Graph* graph = create_graph(5);

    // Add edges to the graph
    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 3);
    add_edge(graph, 3, 4);

    // Check if the graph is connected
    if (is_connected(graph)) {
        // Color the graph using the greedy algorithm
        int* colors = greedy_coloring(graph);

        // Print the coloring of the graph
        print_coloring(graph, colors);

        // Free the memory allocated for the graph and the color array
        free_graph(graph, colors);
    } else {
        printf("The graph is not connected, so it cannot be colored.\n");
    }

    return 0;
}