//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 5  // number of vertices

int graph[N][N];
int colors[N];  // color assigned to each vertex
int best_colors[N];  // best solution found so far
int num_solutions = 0;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

bool is_safe(int vertex, int color) {
    for (int i = 0; i < N; i++) {
        if (graph[vertex][i] && colors[i] == color) {
            return false;
        }
    }
    return true;
}

void graph_color(int vertex) {
    if (vertex == N) {
        // All vertices have been colored
        num_solutions++;
        for (int i = 0; i < N; i++) {
            best_colors[i] = colors[i];
        }
        return;
    }

    // Try all possible colors for the current vertex
    for (int color = 1; color <= N; color++) {
        if (is_safe(vertex, color)) {
            colors[vertex] = color;
            graph_color(vertex + 1);
            colors[vertex] = 0;  // Backtrack
        }
    }
}

void print_solution() {
    printf("Solution %d:\n", num_solutions);
    for (int i = 0; i < N; i++) {
        printf("Vertex %d: Color %d\n", i, best_colors[i]);
    }
    printf("\n");
}

int main() {
    // Initialize the graph
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            graph[i][j] = 0;
        }
    }

    // Add some edges to the graph
    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[1][2] = 1;
    graph[1][3] = 1;
    graph[2][3] = 1;
    graph[2][4] = 1;
    graph[3][4] = 1;

    // Initialize the colors
    for (int i = 0; i < N; i++) {
        colors[i] = 0;
    }

    // Initialize the best solution
    for (int i = 0; i < N; i++) {
        best_colors[i] = 0;
    }

    // Start the graph coloring process
    graph_color(0);

    // Print the solutions
    for (int i = 1; i <= num_solutions; i++) {
        print_solution();
    }

    return 0;
}