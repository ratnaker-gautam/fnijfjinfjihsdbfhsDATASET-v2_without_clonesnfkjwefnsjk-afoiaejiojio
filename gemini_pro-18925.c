//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 20 // Grid size

int grid[N][N]; // Grid of cells
int visited[N][N]; // Grid of visited cells

// Function to generate a random grid
void generate_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2; // 0 for closed, 1 for open
        }
    }
}

// Function to perform depth-first search from a given cell
void dfs(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) { // Out of bounds
        return;
    }
    if (visited[x][y] || grid[x][y] == 0) { // Already visited or closed
        return;
    }
    visited[x][y] = 1; // Mark cell as visited
    dfs(x, y + 1); // Visit right neighbor
    dfs(x, y - 1); // Visit left neighbor
    dfs(x - 1, y); // Visit upper neighbor
    dfs(x + 1, y); // Visit lower neighbor
}

// Function to check if the grid percolates
int percolates() {
    for (int i = 0; i < N; i++) { // Check top row
        if (grid[i][0] == 1) {
            dfs(i, 0); // Start DFS from top row
            if (visited[N - 1][N - 1]) { // If reached bottom row
                return 1; // Grid percolates
            }
        }
    }
    return 0; // Grid does not percolate
}

// Main function
int main() {
    srand(time(NULL)); // Initialize random seed

    // Generate random grid
    generate_grid();

    // Check if grid percolates
    int result = percolates();

    // Print result
    printf("Grid percolates: ");
    if (result) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    // Print grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    exit(EXIT_SUCCESS);
}