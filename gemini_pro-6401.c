//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Graph data structure
typedef struct Graph {
    int num_vertices;
    int num_edges;
    int** adjacency_matrix;
} Graph;

// Create a new graph with the given number of vertices and edges
Graph* create_graph(int num_vertices, int num_edges) {
    Graph* graph = malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->num_edges = num_edges;
    graph->adjacency_matrix = malloc(num_vertices * sizeof(int*));
    for (int i = 0; i < num_vertices; i++) {
        graph->adjacency_matrix[i] = malloc(num_vertices * sizeof(int));
    }

    // Initialize the adjacency matrix to 0 (indicating no edges)
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }

    return graph;
}

// Free the memory allocated for the graph
void free_graph(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        free(graph->adjacency_matrix[i]);
    }
    free(graph->adjacency_matrix);
    free(graph);
}

// Add an edge to the graph
void add_edge(Graph* graph, int vertex1, int vertex2) {
    graph->adjacency_matrix[vertex1][vertex2] = 1;
    graph->adjacency_matrix[vertex2][vertex1] = 1;
}

// Check if the graph is connected
bool is_connected(Graph* graph) {
    // Create a visited array to keep track of which vertices have been visited
    bool* visited = malloc(graph->num_vertices * sizeof(bool));
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }

    // Perform a depth-first search starting from vertex 0
    dfs(graph, 0, visited);

    // Check if all vertices have been visited
    for (int i = 0; i < graph->num_vertices; i++) {
        if (!visited[i]) {
            return false;
        }
    }

    // Free the visited array
    free(visited);

    return true;
}

// Perform a depth-first search starting from the given vertex
void dfs(Graph* graph, int vertex, bool* visited) {
    // Mark the vertex as visited
    visited[vertex] = true;

    // Iterate over all adjacent vertices
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adjacency_matrix[vertex][i] == 1 && !visited[i]) {
            dfs(graph, i, visited);
        }
    }
}

// Color the graph using the greedy algorithm
int* greedy_coloring(Graph* graph) {
    // Create a color array to store the color of each vertex
    int* colors = malloc(graph->num_vertices * sizeof(int));

    // Initialize all colors to -1 (indicating no color)
    for (int i = 0; i < graph->num_vertices; i++) {
        colors[i] = -1;
    }

    // Iterate over all vertices
    for (int i = 0; i < graph->num_vertices; i++) {
        // If the vertex is not colored, color it with the first available color
        if (colors[i] == -1) {
            int color = 0;
            while (true) {
                // Check if the color is available for the vertex
                bool available = true;
                for (int j = 0; j < graph->num_vertices; j++) {
                    if (graph->adjacency_matrix[i][j] == 1 && colors[j] == color) {
                        available = false;
                        break;
                    }
                }

                // If the color is available, assign it to the vertex
                if (available) {
                    colors[i] = color;
                    break;
                }

                // Increment the color
                color++;
            }
        }
    }

    return colors;
}

// Print the coloring of the graph
void print_coloring(Graph* graph, int* colors) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d: Color %d\n", i, colors[i]);
    }
}

int main() {
    // Create a graph with 5 vertices and 6 edges
    Graph* graph = create_graph(5, 6);

    // Add edges to the graph
    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 1, 4);
    add_edge(graph, 2, 3);
    add_edge(graph, 3, 4);

    // Check if the graph is connected
    if (is_connected(graph)) {
        printf("The graph is connected.\n");
    } else {
        printf("The graph is not connected.\n");
    }

    // Color the graph using the greedy algorithm
    int* colors = greedy_coloring(graph);

    // Print the coloring of the graph
    print_coloring(graph, colors);

    // Free the memory allocated for the graph and the colors array
    free_graph(graph);
    free(colors);

    return 0;
}