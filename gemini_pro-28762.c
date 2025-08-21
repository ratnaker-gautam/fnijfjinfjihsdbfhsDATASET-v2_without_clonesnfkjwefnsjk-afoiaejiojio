//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Graph data structure
typedef struct Graph {
    int vertices;
    int edges;
    int **adj_matrix;  // Adjacency matrix
    int *colors;       // Colors assigned to vertices
} Graph;

// Create a new graph
Graph* create_graph(int vertices, int edges) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->vertices = vertices;
    graph->edges = edges;

    // Create adjacency matrix
    graph->adj_matrix = (int**)malloc(vertices * sizeof(int*));
    for (int i = 0; i < vertices; i++) {
        graph->adj_matrix[i] = (int*)malloc(vertices * sizeof(int));
        for (int j = 0; j < vertices; j++) {
            graph->adj_matrix[i][j] = 0;
        }
    }

    // Create colors array
    graph->colors = (int*)malloc(vertices * sizeof(int));
    for (int i = 0; i < vertices; i++) {
        graph->colors[i] = -1;
    }

    return graph;
}

// Free the graph
void free_graph(Graph* graph) {
    for (int i = 0; i < graph->vertices; i++) {
        free(graph->adj_matrix[i]);
    }
    free(graph->adj_matrix);
    free(graph->colors);
    free(graph);
}

// Print the graph
void print_graph(Graph* graph) {
    printf("Vertices: %d\n", graph->vertices);
    printf("Edges: %d\n", graph->edges);
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            printf("%d ", graph->adj_matrix[i][j]);
        }
        printf("\n");
    }
    printf("Colors:\n");
    for (int i = 0; i < graph->vertices; i++) {
        printf("%d ", graph->colors[i]);
    }
    printf("\n");
}

// Check if the graph is valid (connected)
bool is_valid_graph(Graph* graph) {
    // Perform a depth-first search to check if the graph is connected
    int visited[graph->vertices];
    for (int i = 0; i < graph->vertices; i++) {
        visited[i] = false;
    }
    dfs(graph, 0, visited);

    // Check if all vertices were visited
    for (int i = 0; i < graph->vertices; i++) {
        if (!visited[i]) {
            return false;
        }
    }

    return true;
}

// Depth-first search
void dfs(Graph* graph, int v, int* visited) {
    visited[v] = true;
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->adj_matrix[v][i] && !visited[i]) {
            dfs(graph, i, visited);
        }
    }
}

// Color the graph using greedy algorithm
void color_graph(Graph* graph) {
    // Initialize colors
    for (int i = 0; i < graph->vertices; i++) {
        graph->colors[i] = -1;
    }

    // Assign colors to vertices
    int color = 0;
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->colors[i] == -1) {
            graph->colors[i] = color++;
            for (int j = 0; j < graph->vertices; j++) {
                if (graph->adj_matrix[i][j] && graph->colors[j] == graph->colors[i]) {
                    graph->colors[j] = -1;
                }
            }
        }
    }
}

// Check if the graph is colored using greedy algorithm
bool is_colored_graph(Graph* graph) {
    // Check if any two adjacent vertices have the same color
    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            if (graph->adj_matrix[i][j] && graph->colors[i] == graph->colors[j]) {
                return false;
            }
        }
    }

    return true;
}

// Main function
int main() {
    // Generate a random graph
    srand(time(NULL));
    int vertices = 10;
    int edges = 20;
    Graph* graph = create_graph(vertices, edges);
    for (int i = 0; i < edges; i++) {
        int v1 = rand() % vertices;
        int v2 = rand() % vertices;
        if (v1 != v2) {
            graph->adj_matrix[v1][v2] = 1;
            graph->adj_matrix[v2][v1] = 1;
        }
    }

    // Check if the graph is valid
    if (!is_valid_graph(graph)) {
        printf("Invalid graph!\n");
        return 1;
    }

    // Color the graph
    color_graph(graph);

    // Check if the graph is colored
    if (!is_colored_graph(graph)) {
        printf("Failed to color the graph!\n");
        return 1;
    }

    // Print the graph
    print_graph(graph);

    // Free the graph
    free_graph(graph);

    return 0;
}