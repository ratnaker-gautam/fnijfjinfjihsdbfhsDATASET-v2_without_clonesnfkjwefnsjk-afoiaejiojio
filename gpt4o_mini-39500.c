//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
    int cost;
    bool visited;
} Node;

Node grid[HEIGHT][WIDTH];

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].x = x;
            grid[y][x].y = y;
            grid[y][x].cost = INT_MAX; // We start with infinite cost like the unknown depth of dreams.
            grid[y][x].visited = false; // Nobody dares to tread these paths yet.
        }
    }
}

void surrealistic_obstacles() {
    // Add some obstacles, like thorns in the garden of love.
    grid[4][4].cost = -1; // An impassable wall.
    grid[5][5].cost = -1; // Another thorn.
    grid[6][6].cost = -1; // Yet another prickly barrier.
}

void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x].cost == -1) {
                printf(" X "); // The thorns.
            } else {
                printf(" . "); // The path yet discovered.
            }
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return false;
    return grid[y][x].cost != -1 && !grid[y][x].visited; // A surrealist dream beneath the canvas, seeking to become reality.
}

void explore_node(int x, int y, int current_cost) {
    if (!is_valid(x, y)) return;

    grid[y][x].visited = true; // We have visited this dreamscape.

    // Surrealistic traversal mirroring the flow of a river.
    if (grid[y][x].cost > current_cost) {
        grid[y][x].cost = current_cost; // Discovering new horizons.

        explore_node(x + 1, y, current_cost + 1);
        explore_node(x, y + 1, current_cost + 1);
        explore_node(x - 1, y, current_cost + 1);
        explore_node(x, y - 1, current_cost + 1);
    }
}

int main() {
    int start_x = 0, start_y = 0; // A naïve beginning, much like a fish entering the cosmic sea.
    initialize_grid();
    surrealistic_obstacles();
    
    explore_node(start_x, start_y, 0);

    printf("Pathfinding in the surrealist panorama:\n");
    print_grid();

    printf("\nCosts of paths in the whimsical garden of existence:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x].cost != -1) {
                printf(" %2d ", grid[y][x].cost);
            } else {
                printf(" X "); // The foils of reality, the barriers to surreal flights.
            }
        }
        printf("\n");
    }
    
    // Now in this dream-like state, we want to depths of the heart.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x].cost < 5) {
                printf("Path found to (%d,%d) with cost %d\n", x, y, grid[y][x].cost);
            }
        }
    }

    printf("In this tangled web, the path is but a fleeting dream.\n");
    return 0;
}