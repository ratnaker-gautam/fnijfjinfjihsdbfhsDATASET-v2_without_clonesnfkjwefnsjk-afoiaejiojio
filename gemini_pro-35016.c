//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Ada Lovelace
/*
 * Ada Lovelace's Graph Coloring Problem Example
 *
 * This program solves the graph coloring problem using a backtracking algorithm.
 * The graph is represented as an adjacency matrix, and the colors are represented
 * as integers. The program finds the minimum number of colors needed to color
 * the graph such that no two adjacent vertices have the same color.
 *
 * The program takes the following input:
 *
 * * The number of vertices in the graph
 * * The number of edges in the graph
 * * The adjacency matrix
 *
 * The program produces the following output:
 *
 * * The minimum number of colors needed to color the graph
 * * The coloring of the graph
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * The maximum number of vertices in the graph.
 */
#define MAX_VERTICES 100

/*
 * The maximum number of edges in the graph.
 */
#define MAX_EDGES 1000

/*
 * The adjacency matrix.
 */
int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];

/*
 * The colors of the vertices.
 */
int vertex_colors[MAX_VERTICES];

/*
 * The minimum number of colors needed to color the graph.
 */
int min_colors;

/*
 * The number of vertices in the graph.
 */
int num_vertices;

/*
 * The number of edges in the graph.
 */
int num_edges;

/*
 * Reads the input from the user.
 */
void read_input() {
    scanf("%d %d", &num_vertices, &num_edges);

    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            scanf("%d", &adjacency_matrix[i][j]);
        }
    }
}

/*
 * Prints the output to the user.
 */
void print_output() {
    printf("%d\n", min_colors);

    for (int i = 0; i < num_vertices; i++) {
        printf("%d ", vertex_colors[i]);
    }

    printf("\n");
}

/*
 * Checks if the graph is colored properly.
 */
int is_colored_properly() {
    for (int i = 0; i < num_vertices; i++) {
        for (int j = i + 1; j < num_vertices; j++) {
            if (adjacency_matrix[i][j] == 1 && vertex_colors[i] == vertex_colors[j]) {
                return 0;
            }
        }
    }

    return 1;
}

/*
 * Finds the minimum number of colors needed to color the graph.
 */
void find_min_colors() {
    min_colors = 1;

    while (!is_colored_properly()) {
        min_colors++;

        for (int i = 0; i < num_vertices; i++) {
            vertex_colors[i] = -1;
        }

        backtrack(0);
    }
}

/*
 * Backtracks to find the minimum number of colors needed to color the graph.
 */
void backtrack(int current_vertex) {
    if (current_vertex == num_vertices) {
        if (is_colored_properly()) {
            find_min_colors();
        }

        return;
    }

    for (int color = 1; color <= min_colors; color++) {
        vertex_colors[current_vertex] = color;

        backtrack(current_vertex + 1);
    }
}

/*
 * Main function.
 */
int main() {
    read_input();

    find_min_colors();

    print_output();

    return 0;
}