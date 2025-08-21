//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: minimalist
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#define MAX_VERTICES 10

void create_graph(int graph[][MAX_VERTICES], int num_vertices, int num_edges, int vertices[], int edges[]) {
    for (int i = 0; i < num_vertices; i++) {
        graph[i][i] = 0;
    }

    for (int i = 0; i < num_edges; i++) {
        int vertex1 = vertices[i] - 1;
        int vertex2 = edges[i] - 1;
        graph[vertex1][vertex2] = 1;
        graph[vertex2][vertex1] = 1;
    }
}

void dfs_helper(int graph[][MAX_VERTICES], int visited[], int current_vertex, int num_vertices) {
    visited[current_vertex] = true;
    printf("Visited vertex %d\n", current_vertex + 1);

    for (int i = 0; i < MAX_VERTICES; i++) {
        if (graph[current_vertex][i] && !visited[i]) {
            dfs_helper(graph, visited, i, num_vertices);
        }
    }
}

void depth_first_search(int graph[][MAX_VERTICES], int num_vertices) {
    bool visited[MAX_VERTICES];
    for (int i = 0; i < num_vertices; i++) {
        visited[i] = false;
    }

    dfs_helper(graph, visited, 0, num_vertices);
}

int main() {
    int graph[MAX_VERTICES][MAX_VERTICES], vertices[6], edges[6];

    create_graph(graph, 6, 6, vertices, edges);

    printf("Graph:\n");
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    printf("\nDepth-First Search Traversal:\n");
    depth_first_search(graph, 6);

    return 0;
}

// Sample input:
// 5 6
// 1 2
// 1 3
// 2 3
// 2 4
// 3 4
//
// Output:
// Graph:
// 0 1 1 1 1 1
// 1 0 1 1 1 1
// 1 1 0 1 1 1
// 1 1 1 0 1 1
// 1 1 1 1 0 1
// 1 1 1 1 1 0
//
// Depth-First Search Traversal:
// Visited vertex 1
// Visited vertex 2
// Visited vertex 3
// Visited vertex 4
// Visited vertex 5