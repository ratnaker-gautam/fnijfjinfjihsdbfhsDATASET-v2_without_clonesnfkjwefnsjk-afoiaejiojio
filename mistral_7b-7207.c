//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 11
#define INF 10000

int graph[MAX_VERTICES][MAX_VERTICES]; // adjacency matrix
int visited[MAX_VERTICES];
int color[MAX_VERTICES];

void dfs(int vertex, int current_color, int remaining_colors) {
    visited[vertex] = 1;
    color[vertex] = current_color;

    for (int i = 0; i < MAX_VERTICES; i++) {
        if (graph[vertex][i] && visited[i] == 0) {
            int neighbor_color = color[i];

            if (neighbor_color == current_color || remaining_colors <= 0) {
                remaining_colors--;
                dfs(i, (current_color + 1) % MAX_VERTICES, remaining_colors);
            }
        }
    }
}

int main() {
    // Initialize the graph
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = 0;
        }
    }

    // Set up the graph with edges
    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[1][0] = 1;
    graph[1][3] = 1;
    graph[2][0] = 1;
    graph[2][3] = 1;
    graph[2][4] = 1;
    graph[3][1] = 1;
    graph[3][2] = 1;
    graph[3][4] = 1;
    graph[3][5] = 1;
    graph[4][2] = 1;
    graph[4][3] = 1;
    graph[4][5] = 1;
    graph[5][3] = 1;
    graph[5][6] = 1;
    graph[6][5] = 1;

    // Initialize all vertices as unvisited and uncolored
    for (int i = 0; i < MAX_VERTICES; i++) {
        visited[i] = 0;
        color[i] = -1;
    }

    // Start coloring from vertex 0
    dfs(0, 0, MAX_VERTICES - 1);

    // Print the coloring result
    printf("Coloring result:\n");
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (color[i] != -1) {
            printf("Vertex %d: Color %d\n", i, color[i]);
        } else {
            printf("Vertex %d: Uncolored\n", i);
        }
    }

    return 0;
}