//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 10
#define ALIVE '#'
#define DEAD '.'

// Function prototypes
void initialize_grid(char grid[SIZE][SIZE]);
void print_grid(char grid[SIZE][SIZE]);
bool percolates(char grid[SIZE][SIZE]);
void dfs(int x, int y, char grid[SIZE][SIZE], bool visited[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    char grid[SIZE][SIZE];
    initialize_grid(grid);
    printf("Initial Grid:\n");
    print_grid(grid);

    if (percolates(grid)) {
        printf("\nThe system percolates! Water has flowing freedom!\n");
    } else {
        printf("\nThe system does not percolate. Water is trapped!\n");
    }

    return 0;
}

void initialize_grid(char grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void print_grid(char grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

bool percolates(char grid[SIZE][SIZE]) {
    bool visited[SIZE][SIZE] = {false};

    for (int j = 0; j < SIZE; ++j) {
        if (grid[0][j] == ALIVE && !visited[0][j]) {
            dfs(0, j, grid, visited);
        }
    }

    for (int j = 0; j < SIZE; ++j) {
        if (visited[SIZE - 1][j]) {
            return true; // It percolates down to the last row
        }
    }
    return false; // It did not percolate down
}

void dfs(int x, int y, char grid[SIZE][SIZE], bool visited[SIZE][SIZE]) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || visited[x][y] || grid[x][y] == DEAD) {
        return;
    }

    visited[x][y] = true; // Mark the cell as visited

    // Explore neighbors
    dfs(x + 1, y, grid, visited); // Down
    dfs(x - 1, y, grid, visited); // Up
    dfs(x, y + 1, grid, visited); // Right
    dfs(x, y - 1, grid, visited); // Left
}