//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Graph structure
typedef struct graph {
    int num_vertices;
    int num_edges;
    int **adj_matrix;
} graph;

// Create a new graph
graph *create_graph(int num_vertices) {
    graph *g = (graph *)malloc(sizeof(graph));
    g->num_vertices = num_vertices;
    g->num_edges = 0;
    g->adj_matrix = (int **)malloc(num_vertices * sizeof(int *));
    for (int i = 0; i < num_vertices; i++) {
        g->adj_matrix[i] = (int *)malloc(num_vertices * sizeof(int));
        for (int j = 0; j < num_vertices; j++) {
            g->adj_matrix[i][j] = 0;
        }
    }
    return g;
}

// Add an edge to the graph
void add_edge(graph *g, int v1, int v2) {
    g->adj_matrix[v1][v2] = 1;
    g->adj_matrix[v2][v1] = 1;
    g->num_edges++;
}

// Print the graph
void print_graph(graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        for (int j = 0; j < g->num_vertices; j++) {
            printf("%d ", g->adj_matrix[i][j]);
        }
        printf("\n");
    }
}

// Check if the graph is connected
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

// Depth-first search
void dfs(graph *g, int v, int *visited) {
    visited[v] = 1;
    for (int i = 0; i < g->num_vertices; i++) {
        if (g->adj_matrix[v][i] == 1 && visited[i] == 0) {
            dfs(g, i, visited);
        }
    }
}

// Check if the graph is bipartite
int is_bipartite(graph *g) {
    int color[g->num_vertices];
    for (int i = 0; i < g->num_vertices; i++) {
        color[i] = -1;
    }
    if (bfs(g, 0, color) == 0) {
        return 0;
    }
    return 1;
}

// Breadth-first search
int bfs(graph *g, int v, int *color) {
    int queue[g->num_vertices];
    int front = 0;
    int rear = 0;
    queue[rear++] = v;
    color[v] = 0;
    while (front != rear) {
        int u = queue[front++];
        for (int i = 0; i < g->num_vertices; i++) {
            if (g->adj_matrix[u][i] == 1 && color[i] == -1) {
                queue[rear++] = i;
                color[i] = 1 - color[u];
            } else if (g->adj_matrix[u][i] == 1 && color[i] == color[u]) {
                return 0;
            }
        }
    }
    return 1;
}

// Graph coloring
int color_graph(graph *g, int *color) {
    int num_colors = 0;
    for (int i = 0; i < g->num_vertices; i++) {
        color[i] = -1;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        if (color[i] == -1) {
            color[i] = num_colors++;
            for (int j = i + 1; j < g->num_vertices; j++) {
                if (g->adj_matrix[i][j] == 1 && color[j] == -1) {
                    color[j] = num_colors++;
                }
            }
        }
    }
    return num_colors;
}

// Main function
int main() {
    int num_vertices = 5;
    graph *g = create_graph(num_vertices);
    add_edge(g, 0, 1);
    add_edge(g, 0, 2);
    add_edge(g, 1, 2);
    add_edge(g, 1, 3);
    add_edge(g, 2, 3);
    add_edge(g, 3, 4);

    printf("Graph:\n");
    print_graph(g);

    if (is_connected(g)) {
        printf("Graph is connected\n");
    } else {
        printf("Graph is not connected\n");
    }

    if (is_bipartite(g)) {
        printf("Graph is bipartite\n");
    } else {
        printf("Graph is not bipartite\n");
    }

    int color[g->num_vertices];
    int num_colors = color_graph(g, color);
    printf("Graph colored with %d colors:\n", num_colors);
    for (int i = 0; i < g->num_vertices; i++) {
        printf("Vertex %d: Color %d\n", i, color[i]);
    }

    return 0;
}