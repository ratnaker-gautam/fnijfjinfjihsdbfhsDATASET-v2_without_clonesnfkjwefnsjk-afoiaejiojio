//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

int grid[GRID_SIZE][GRID_SIZE];
int visited[GRID_SIZE][GRID_SIZE];

// Function to generate a random grid
void generate_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is valid
int is_valid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && !visited[x][y]);
}

// Function to perform DFS on the grid
void dfs(int x, int y, int direction) {
    visited[x][y] = 1;
    // Check if the cell is at the bottom of the grid
    if (x == GRID_SIZE - 1) {
        printf("Percolated!\n");
        exit(0);
    }
    // Check if the cell can move in the given direction
    if (direction == 0 && is_valid(x + 1, y)) {
        dfs(x + 1, y, direction);
    } else if (direction == 1 && is_valid(x, y + 1)) {
        dfs(x, y + 1, direction);
    } else if (direction == 2 && is_valid(x - 1, y)) {
        dfs(x - 1, y, direction);
    } else if (direction == 3 && is_valid(x, y - 1)) {
        dfs(x, y - 1, direction);
    } else {
        // If the cell cannot move in any direction, backtrack
        if (direction == 0) {
            dfs(x - 1, y, 2);
        } else if (direction == 1) {
            dfs(x, y - 1, 3);
        } else if (direction == 2) {
            dfs(x + 1, y, 0);
        } else if (direction == 3) {
            dfs(x, y + 1, 1);
        }
    }
}

int main() {
    srand(time(NULL));
    generate_grid();
    print_grid();
    dfs(0, 0, 0);
    printf("Did not percolate.\n");
    return 0;
}