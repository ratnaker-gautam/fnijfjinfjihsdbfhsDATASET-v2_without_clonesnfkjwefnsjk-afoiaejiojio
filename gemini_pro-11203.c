//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

// Graph data structure
typedef struct Graph {
    int num_vertices;
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

// Create a new graph with the given number of vertices
Graph* create_graph(int num_vertices) {
    Graph* graph = (Graph*) malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;

    // Initialize the adjacency matrix to all zeros
    for (int i = 0; i < num_vertices; i++) {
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
}

// Check if the graph is connected
bool is_connected(Graph* graph) {
    // Create a visited array to keep track of which vertices have been visited
    bool visited[MAX_VERTICES];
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

    return true;
}

// Perform a depth-first search starting from the given vertex
void dfs(Graph* graph, int vertex, bool* visited) {
    visited[vertex] = true;

    // Visit all adjacent vertices
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adj_matrix[vertex][i] == 1 && !visited[i]) {
            dfs(graph, i, visited);
        }
    }
}

// Color the graph using the greedy algorithm
int* greedy_coloring(Graph* graph) {
    // Create a color array to store the color of each vertex
    int* colors = (int*) malloc(sizeof(int) * graph->num_vertices);

    // Initialize all vertices to uncolored
    for (int i = 0; i < graph->num_vertices; i++) {
        colors[i] = -1;
    }

    // Loop through the vertices in order of decreasing degree
    int degrees[MAX_VERTICES];
    for (int i = 0; i < graph->num_vertices; i++) {
        degrees[i] = 0;
        for (int j = 0; j < graph->num_vertices; j++) {
            degrees[i] += graph->adj_matrix[i][j];
        }
    }

    // Sort the vertices by degree
    for (int i = 0; i < graph->num_vertices; i++) {
        for (int j = i + 1; j < graph->num_vertices; j++) {
            if (degrees[i] < degrees[j]) {
                int temp = degrees[i];
                degrees[i] = degrees[j];
                degrees[j] = temp;

                temp = colors[i];
                colors[i] = colors[j];
                colors[j] = temp;
            }
        }
    }

    // Color each vertex with the smallest available color
    int available_colors[MAX_VERTICES];
    for (int i = 0; i < graph->num_vertices; i++) {
        // Find the smallest available color
        for (int j = 0; j < graph->num_vertices; j++) {
            available_colors[j] = true;
        }
        for (int j = 0; j < graph->num_vertices; j++) {
            if (graph->adj_matrix[i][j] == 1 && colors[j] != -1) {
                available_colors[colors[j]] = false;
            }
        }
        int color = 0;
        while (!available_colors[color]) {
            color++;
        }

        // Assign the color to the vertex
        colors[i] = color;
    }

    return colors;
}

// Print the graph coloring
void print_coloring(Graph* graph, int* colors) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d: Color %d\n", i, colors[i]);
    }
}

// Free the memory allocated for the graph and the coloring
void free_graph(Graph* graph, int* colors) {
    free(graph);
    free(colors);
}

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
    if (!is_connected(graph)) {
        printf("Error: The graph is not connected.\n");
        return 1;
    }

    // Color the graph using the greedy algorithm
    int* colors = greedy_coloring(graph);

    // Print the graph coloring
    print_coloring(graph, colors);

    // Free the memory allocated for the graph and the coloring
    free_graph(graph, colors);

    return 0;
}