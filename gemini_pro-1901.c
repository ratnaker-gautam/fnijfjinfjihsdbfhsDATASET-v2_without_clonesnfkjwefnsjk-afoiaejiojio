//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// vision: simulate a 2D percolation process, where particles randomly fall through a grid of obstacles

// grid dimensions
#define WIDTH 100
#define HEIGHT 100

// probability of an obstacle at each grid point
#define OBSTACLE_PROB 0.5

// data structure to represent the grid
typedef struct {
    int grid[WIDTH][HEIGHT];  // 1 for obstacle, 0 for open
    int visited[WIDTH][HEIGHT];  // 1 for visited, 0 for unvisited
} Grid;

// function to initialize the grid with random obstacles
void initGrid(Grid *grid) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid->grid[i][j] = (rand() < RAND_MAX * OBSTACLE_PROB) ? 1 : 0;
            grid->visited[i][j] = 0;
        }
    }
}

// function to print the grid
void printGrid(Grid *grid) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid->grid[i][j]);
        }
        printf("\n");
    }
}

// function to perform a depth-first search (DFS) to find a path from the top to the bottom of the grid
int dfs(Grid *grid, int x, int y) {
    // mark the current cell as visited
    grid->visited[x][y] = 1;

    // if we have reached the bottom of the grid, return true
    if (y == HEIGHT - 1) {
        return 1;
    }

    // otherwise, recursively explore all adjacent cells
    int found = 0;
    if (x > 0 && !grid->visited[x - 1][y] && !grid->grid[x - 1][y]) {
        found |= dfs(grid, x - 1, y);
    }
    if (x < WIDTH - 1 && !grid->visited[x + 1][y] && !grid->grid[x + 1][y]) {
        found |= dfs(grid, x + 1, y);
    }
    if (y > 0 && !grid->visited[x][y - 1] && !grid->grid[x][y - 1]) {
        found |= dfs(grid, x, y - 1);
    }
    if (y < HEIGHT - 1 && !grid->visited[x][y + 1] && !grid->grid[x][y + 1]) {
        found |= dfs(grid, x, y + 1);
    }

    // return true if a path was found, otherwise return false
    return found;
}

// function to simulate the percolation process
int main() {
    // initialize the random number generator
    srand(time(NULL));

    // create a grid
    Grid grid;

    // initialize the grid with random obstacles
    initGrid(&grid);

    // print the grid
    printGrid(&grid);

    // perform a DFS to find a path from the top to the bottom of the grid
    int found = dfs(&grid, 0, 0);

    // print whether or not a path was found
    printf("Path found: %s\n", found ? "true" : "false");

    return 0;
}