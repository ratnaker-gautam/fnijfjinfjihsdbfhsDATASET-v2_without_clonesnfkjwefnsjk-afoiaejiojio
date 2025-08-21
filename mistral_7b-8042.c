//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_COLOR 6

// Define grid graph structure
typedef struct {
    int grid[WIDTH][HEIGHT];
    int color[WIDTH][HEIGHT];
} GridGraph;

// Function to check if there is a conflict in coloring a cell
bool conflict(int x, int y, int color, GridGraph *graph) {
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < WIDTH && j >= 0 && j < HEIGHT && graph->color[i][j] == color) {
                return true;
            }
        }
    }
    return false;
}

// Function to apply Myrvold-Levenshtein graph coloring algorithm
void graph_color(GridGraph *graph) {
    srand(time(NULL));
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int color = 0;
            while (true) {
                color = rand() % MAX_COLOR;
                if (!conflict(x, y, color, graph)) {
                    graph->color[x][y] = color;
                    break;
                }
            }
        }
    }
}

// Function to print the colored grid graph
void print_grid(GridGraph *graph) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%d ", graph->color[x][y]);
        }
        printf("\n");
    }
}

// Initialize grid graph with random values
void init_grid(GridGraph *graph) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            graph->grid[x][y] = rand() % 100;
        }
    }
}

int main() {
    GridGraph graph;
    init_grid(&graph);
    printf("Uncolored grid graph:\n");
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%d ", graph.grid[x][y]);
        }
        printf("\n");
    }
    graph_color(&graph);
    printf("\nColored grid graph:\n");
    print_grid(&graph);
    return 0;
}