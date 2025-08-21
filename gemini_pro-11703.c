//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Graph data structure
typedef struct graph {
    int num_vertices;
    int num_edges;
    int **adj_matrix;
} graph;

// Function to create a new graph
graph *create_graph(int num_vertices) {
    graph *g = malloc(sizeof(graph));
    g->num_vertices = num_vertices;
    g->num_edges = 0;
    g->adj_matrix = malloc(num_vertices * sizeof(int *));
    for (int i = 0; i < num_vertices; i++) {
        g->adj_matrix[i] = malloc(num_vertices * sizeof(int));
        for (int j = 0; j < num_vertices; j++) {
            g->adj_matrix[i][j] = 0;
        }
    }
    return g;
}

// Function to add an edge to a graph
void add_edge(graph *g, int v1, int v2) {
    g->adj_matrix[v1][v2] = 1;
    g->adj_matrix[v2][v1] = 1;
    g->num_edges++;
}

// Function to print a graph
void print_graph(graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        for (int j = 0; j < g->num_vertices; j++) {
            printf("%d ", g->adj_matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a graph is connected
int is_connected(graph *g) {
    int visited[g->num_vertices];
    for (int i = 0; i < g->num_vertices; i++) {
        visited[i] = 0;
    }
    dfs(g, 0, visited);
    for (int i = 0; i < g->num_vertices; i++) {
        if (visited[i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to perform a depth-first search on a graph
void dfs(graph *g, int v, int *visited) {
    visited[v] = 1;
    for (int i = 0; i < g->num_vertices; i++) {
        if (g->adj_matrix[v][i] == 1 && visited[i] == 0) {
            dfs(g, i, visited);
        }
    }
}

// Function to check if a graph is bipartite
int is_bipartite(graph *g) {
    int color[g->num_vertices];
    for (int i = 0; i < g->num_vertices; i++) {
        color[i] = -1;
    }
    color[0] = 0;
    for (int i = 0; i < g->num_vertices; i++) {
        if (color[i] == -1) {
            if (!bfs(g, i, color)) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to perform a breadth-first search on a graph
int bfs(graph *g, int v, int *color) {
    int queue[g->num_vertices];
    int front = 0;
    int rear = 0;
    queue[rear++] = v;
    while (front != rear) {
        int u = queue[front++];
        for (int i = 0; i < g->num_vertices; i++) {
            if (g->adj_matrix[u][i] == 1 && color[i] == -1) {
                color[i] = 1 - color[u];
                queue[rear++] = i;
            } else if (g->adj_matrix[u][i] == 1 && color[i] == color[u]) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to color a graph
int *color_graph(graph *g) {
    int *color = malloc(g->num_vertices * sizeof(int));
    for (int i = 0; i < g->num_vertices; i++) {
        color[i] = -1;
    }
    color[0] = 0;
    for (int i = 1; i < g->num_vertices; i++) {
        int available_colors[g->num_vertices];
        for (int j = 0; j < g->num_vertices; j++) {
            available_colors[j] = 1;
        }
        for (int j = 0; j < g->num_vertices; j++) {
            if (g->adj_matrix[i][j] == 1 && color[j] != -1) {
                available_colors[color[j]] = 0;
            }
        }
        for (int j = 0; j < g->num_vertices; j++) {
            if (available_colors[j] == 1) {
                color[i] = j;
                break;
            }
        }
    }
    return color;
}

// Main function
int main() {
    // Create a graph
    graph *g = create_graph(6);

    // Add edges to the graph
    add_edge(g, 0, 1);
    add_edge(g, 0, 2);
    add_edge(g, 1, 3);
    add_edge(g, 1, 4);
    add_edge(g, 2, 4);
    add_edge(g, 2, 5);

    // Print the graph
    printf("Graph:\n");
    print_graph(g);

    // Check if the graph is connected
    if (is_connected(g)) {
        printf("Graph is connected.\n");
    } else {
        printf("Graph is not connected.\n");
    }

    // Check if the graph is bipartite
    if (is_bipartite(g)) {
        printf("Graph is bipartite.\n");
    } else {
        printf("Graph is not bipartite.\n");
    }

    // Color the graph
    int *color = color_graph(g);

    // Print the colored graph
    printf("Colored graph:\n");
    for (int i = 0; i < g->num_vertices; i++) {
        printf("Vertex %d: Color %d\n", i, color[i]);
    }

    return 0;
}