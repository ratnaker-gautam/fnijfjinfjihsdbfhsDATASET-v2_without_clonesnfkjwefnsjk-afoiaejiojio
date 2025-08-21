//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10     // Define the size of the grid
#define PROBABILITY 40  // Probability of a site being open (percentage)

typedef enum { CLOSED, OPEN } SiteStatus;

typedef struct {
    SiteStatus status;
} Site;

Site grid[SIZE][SIZE]; // The percolation grid

// Function prototypes
void initialize_grid();
void print_grid();
void open_site(int x, int y);
bool is_percolating();
bool dfs(int x, int y, bool visited[SIZE][SIZE]);

int main() {
    srand(time(0)); // Seed random number generator
    initialize_grid();
    print_grid();
    
    if (is_percolating()) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}

// Initialize the grid with sites either closed or open
void initialize_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 100 < PROBABILITY) {
                grid[i][j].status = OPEN;
            } else {
                grid[i][j].status = CLOSED;
            }
        }
    }
}

// Print the current state of the grid
void print_grid() {
    printf("Current Percolation Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j].status == OPEN) {
                printf("O ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

// Open a specific site
void open_site(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        grid[x][y].status = OPEN;
    }
}

// Check if the system percolates using DFS
bool is_percolating() {
    bool visited[SIZE][SIZE] = { false };
    
    for (int j = 0; j < SIZE; j++) {
        if (grid[0][j].status == OPEN && !visited[0][j]) {
            if (dfs(0, j, visited)) {
                return true;
            }
        }
    }
    return false;
}

// Depth-first search to explore if there’s a path from top to bottom
bool dfs(int x, int y, bool visited[SIZE][SIZE]) {
    if (x == SIZE - 1) return true; // Reached the last row
    
    visited[x][y] = true; // Mark this site as visited
    
    // Move to adjacent sites
    int directions[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
    
    for (int i = 0; i < 4; i++) {
        int new_x = x + directions[i][0];
        int new_y = y + directions[i][1];
        // Check bounds and if the site is open and not visited
        if (new_x >= 0 && new_x < SIZE && new_y >= 0 && new_y < SIZE &&
            grid[new_x][new_y].status == OPEN && !visited[new_x][new_y]) {
            if (dfs(new_x, new_y, visited)) {
                return true; // Found a path to the last row
            }
        }
    }
    
    return false; // No path found
}