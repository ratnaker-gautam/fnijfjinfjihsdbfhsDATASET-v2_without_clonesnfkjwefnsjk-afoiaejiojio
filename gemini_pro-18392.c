//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5 // Number of vertices
#define M 10 // Number of edges

// Graph represented as an adjacency matrix
int adj[N][N];

// Colors represented as an array of integers
int colors[N];

// Function to check if a vertex can be colored with a given color
int is_safe(int v, int color) {
    for (int i = 0; i < N; i++) {
        if (adj[v][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Function to color the graph using backtracking
int graph_color(int v) {
    if (v == N) {
        return 1; // All vertices have been colored successfully
    }

    for (int c = 1; c <= N; c++) {
        if (is_safe(v, c)) {
            colors[v] = c;

            if (graph_color(v + 1)) {
                return 1; // Coloring is successful
            }

            colors[v] = 0; // Backtrack
        }
    }

    return 0; // Coloring is not possible
}

// Function to generate a random graph
void generate_graph() {
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            adj[i][j] = rand() % 2;
            adj[j][i] = adj[i][j];
        }
    }
}

// Function to print the graph
void print_graph() {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }
}

// Function to print the coloring
void print_coloring() {
    printf("Vertex Colorings:\n");
    for (int i = 0; i < N; i++) {
        printf("Vertex %d: %d\n", i + 1, colors[i]);
    }
}

// Main function
int main() {
    generate_graph();
    print_graph();

    if (graph_color(0)) {
        print_coloring();
    } else {
        printf("Graph cannot be colored with %d colors\n", N);
    }

    return 0;
}