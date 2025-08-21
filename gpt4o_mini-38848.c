//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 5
#define NUM_COLORS 3

// Function to check if the current color assignment is safe for vertex
bool isSafe(int graph[MAX_VERTICES][MAX_VERTICES], int vertex, int colors[], int color) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (graph[vertex][i] && colors[i] == color) {
            printf("Uh oh! Vertices %d and %d got the same color! Color clash!\n", vertex, i);
            return false;
        }
    }
    return true;
}

// Function to solve the graph coloring problem using backtracking
bool graphColoringUtil(int graph[MAX_VERTICES][MAX_VERTICES], int m, int colors[], int vertex) {
    if (vertex == MAX_VERTICES) {
        printf("Success! Everyone's color matched perfectly. Here's the final color arrangement: \n");
        for (int i = 0; i < MAX_VERTICES; i++) {
            printf("Vertex %d -> Color %d\n", i, colors[i]);
        }
        return true;
    }

    for (int color = 1; color <= m; color++) {
        if (isSafe(graph, vertex, colors, color)) {
            colors[vertex] = color;
            printf("Vertex %d is getting a splash of color %d. Looking good!\n", vertex, color);

            if (graphColoringUtil(graph, m, colors, vertex + 1))
                return true;

            printf("Hmm, color %d didn't suit Vertex %d. Let's try another one...\n", color, vertex);
            colors[vertex] = 0; // Backtrack
        }
    }

    printf("Alas! No colors left for Vertex %d. Everybody's going home without a new outfit...\n", vertex);
    return false;
}

// Function to solve the graph coloring problem
void graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int m) {
    int colors[MAX_VERTICES] = {0}; // Initial color of each vertex

    if (!graphColoringUtil(graph, m, colors, 0)) {
        printf("The party was a disaster! We couldn't color the graph with %d colors!\n", m);
        return;
    }
}

// Main program
int main() {
    printf("Welcome to the Ultimate Graph Coloring Party!\n");
    printf("We're going to make sure no two adjacent vertices end up in the same color. Let's roll!\n");

    // Example graph with 5 vertices
    int graph[MAX_VERTICES][MAX_VERTICES] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {1, 1, 1, 0, 0},
        {0, 1, 1, 0, 0}
    };

    int m = NUM_COLORS; // Number of colors
    graphColoring(graph, m);

    printf("Thanks for attending the graph coloring party! Until next time, stay colorful!\n");
    return 0;
}