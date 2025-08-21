//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5 // Number of vertices in the graph

// Function to check if the given coloring is valid
int is_valid_coloring(int graph[N][N], int colors[N]) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (graph[i][j] && colors[i] == colors[j]) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to print the given coloring
void print_coloring(int colors[N]) {
    for (int i = 0; i < N; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

// Function to generate a random coloring
void generate_random_coloring(int colors[N]) {
    for (int i = 0; i < N; i++) {
        colors[i] = rand() % N;
    }
}

// Function to solve the graph coloring problem using a backtracking algorithm
int graph_coloring(int graph[N][N], int colors[N], int k) {
    if (k == N) {
        if (is_valid_coloring(graph, colors)) {
            print_coloring(colors);
            return 1;
        } else {
            return 0;
        }
    }

    for (int i = 0; i < N; i++) {
        colors[k] = i;
        if (graph_coloring(graph, colors, k + 1)) {
            return 1;
        }
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random graph
    int graph[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            graph[i][j] = rand() % 2;
        }
    }

    // Print the graph
    printf("Graph:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    // Generate a random coloring
    int colors[N];
    generate_random_coloring(colors);

    // Print the random coloring
    printf("Random coloring:\n");
    print_coloring(colors);

    // Solve the graph coloring problem
    if (graph_coloring(graph, colors, 0)) {
        printf("Solution found:\n");
    } else {
        printf("No solution found.\n");
    }

    return 0;
}