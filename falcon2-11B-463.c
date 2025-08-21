//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_V 100
#define MAX_E 100

typedef struct {
    int id;
    int color;
} Vertex;

typedef struct {
    int source;
    int target;
} Edge;

int graph[MAX_V][MAX_V];
int visited[MAX_V];
int color[MAX_V];
int edge_count;

int color_graph(Vertex *vertices, int num_vertices, Edge *edges, int num_edges) {
    int i, j;

    // Initialize color array with -1
    for (i = 0; i < num_vertices; i++) {
        visited[i] = 0;
        color[i] = -1;
    }

    // Find the maximum color used in the graph
    int max_color = 0;
    for (i = 0; i < num_vertices; i++) {
        if (color[i] > max_color) {
            max_color = color[i];
        }
    }

    // Find the minimum color used in the graph
    int min_color = max_color + 1;
    while (min_color <= max_color) {
        if (min_color == max_color) {
            return 0; // No possible solution
        }
        for (i = 0; i < num_vertices; i++) {
            if (color[i] == max_color) {
                visited[i] = 1;
            }
        }
        for (i = 0; i < num_edges; i++) {
            Edge edge = edges[i];
            if (visited[edge.source] && visited[edge.target]) {
                if (color[edge.source] == color[edge.target]) {
                    return 0; // No possible solution
                }
                else {
                    color[edge.target] = (color[edge.source] + 1) % min_color;
                }
            }
        }
        min_color++;
    }

    // No solution found
    return -1;
}

int main() {
    Vertex vertices[MAX_V];
    Edge edges[MAX_E];
    int num_vertices = 5;
    int num_edges = 4;

    for (int i = 0; i < num_vertices; i++) {
        vertices[i].id = i;
        vertices[i].color = 0;
    }

    for (int i = 0; i < num_edges; i++) {
        Edge edge = {i, i + 1};
        edges[i] = edge;
    }

    int result = color_graph(vertices, num_vertices, edges, num_edges);

    if (result == 0) {
        printf("There is no possible solution.\n");
    }
    else if (result == -1) {
        printf("No solution found.\n");
    }
    else {
        printf("The graph is %d-colorable.\n", result);
    }

    return 0;
}