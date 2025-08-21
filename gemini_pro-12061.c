//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

// Graph data structure
typedef struct Graph {
    int num_vertices;
    int** adjacency_matrix;
} Graph;

// Function to create a new graph with the given number of vertices
Graph* create_graph(int num_vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->adjacency_matrix = (int**)malloc(sizeof(int*) * num_vertices);
    for (int i = 0; i < num_vertices; i++) {
        graph->adjacency_matrix[i] = (int*)malloc(sizeof(int) * num_vertices);
        for (int j = 0; j < num_vertices; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }
    return graph;
}

// Function to add an edge to the graph
void add_edge(Graph* graph, int vertex1, int vertex2) {
    graph->adjacency_matrix[vertex1][vertex2] = 1;
    graph->adjacency_matrix[vertex2][vertex1] = 1;
}

// Function to check if the graph is connected
bool is_connected(Graph* graph) {
    // Perform a DFS traversal of the graph to check if all vertices are reachable from each other
    int* visited = (int*)malloc(sizeof(int) * graph->num_vertices);
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = 0;
    }
    dfs(graph, 0, visited);
    for (int i = 0; i < graph->num_vertices; i++) {
        if (visited[i] == 0) {
            return false;
        }
    }
    return true;
}

// Function to perform a DFS traversal of the graph
void dfs(Graph* graph, int vertex, int* visited) {
    visited[vertex] = 1;
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adjacency_matrix[vertex][i] == 1 && visited[i] == 0) {
            dfs(graph, i, visited);
        }
    }
}

// Function to color the graph using the greedy algorithm
int* greedy_coloring(Graph* graph) {
    int* colors = (int*)malloc(sizeof(int) * graph->num_vertices);
    for (int i = 0; i < graph->num_vertices; i++) {
        colors[i] = -1;
    }
    int available_colors[graph->num_vertices];
    for (int i = 0; i < graph->num_vertices; i++) {
        available_colors[i] = 1;
    }
    for (int i = 0; i < graph->num_vertices; i++) {
        for (int j = 0; j < graph->num_vertices; j++) {
            if (graph->adjacency_matrix[i][j] == 1 && colors[j] != -1) {
                available_colors[colors[j]] = 0;
            }
        }
        int color = -1;
        for (int j = 0; j < graph->num_vertices; j++) {
            if (available_colors[j] == 1) {
                color = j;
                break;
            }
        }
        colors[i] = color;
        for (int j = 0; j < graph->num_vertices; j++) {
            available_colors[j] = 1;
        }
    }
    return colors;
}

// Function to print the coloring of the graph
void print_coloring(Graph* graph, int* colors) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d: Color %d\n", i, colors[i]);
    }
}

int main() {
    // Create a new graph with 6 vertices
    Graph* graph = create_graph(6);

    // Add edges to the graph
    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 3);
    add_edge(graph, 3, 4);
    add_edge(graph, 4, 5);

    // Check if the graph is connected
    if (!is_connected(graph)) {
        printf("The graph is not connected.\n");
        return 1;
    }

    // Color the graph using the greedy algorithm
    int* colors = greedy_coloring(graph);

    // Print the coloring of the graph
    print_coloring(graph, colors);

    return 0;
}