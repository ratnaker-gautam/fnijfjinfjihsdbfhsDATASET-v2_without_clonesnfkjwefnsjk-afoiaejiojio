//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 100

int graph[MAX_VERTICES][MAX_VERTICES]; // Adjacency matrix representation of the graph
int num_vertices; // Number of vertices in the graph
int num_edges; // Number of edges in the graph
int *color; // Array to store the color assigned to each vertex
int *parent; // Array to store the parent of each vertex in the depth-first search
int time_taken; // Time taken to solve the problem

void init_graph() {
    srand(time(NULL));
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void read_graph() {
    printf("Enter the number of vertices: ");
    scanf("%d", &num_vertices);
    printf("Enter the number of edges: ");
    scanf("%d", &num_edges);
    for (int i = 0; i < num_edges; i++) {
        int u, v;
        printf("Enter the endpoints of edge %d: ", i + 1);
        scanf("%d%d", &u, &v);
        graph[u][v] = graph[v][u] = 1;
    }
}

void color_graph() {
    color = malloc(num_vertices * sizeof(int));
    parent = malloc(num_vertices * sizeof(int));
    for (int i = 0; i < num_vertices; i++) {
        color[i] = -1;
        parent[i] = -1;
    }
    time_taken = 0;
    dfs(0);
    printf("Time taken: %d ms\n", time_taken);
}

void dfs(int v) {
    int t = time(NULL);
    if (color[v]!= -1) {
        time_taken += (int)difftime(t, time(NULL));
        return;
    }
    color[v] = rand() % MAX_COLORS;
    for (int u = 0; u < num_vertices; u++) {
        if (graph[v][u]) {
            parent[u] = v;
            dfs(u);
        }
    }
}

int main() {
    init_graph();
    read_graph();
    color_graph();
    return 0;
}