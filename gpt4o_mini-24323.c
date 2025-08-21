//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
    int **grid;
    int size;
} PercolationSystem;

// Function to create a new percolation system
PercolationSystem* create_system(int size) {
    PercolationSystem *system = malloc(sizeof(PercolationSystem));
    system->size = size;
    system->grid = malloc(size * sizeof(int*));

    for (int i = 0; i < size; i++) {
        system->grid[i] = malloc(size * sizeof(int));
        for (int j = 0; j < size; j++) {
            system->grid[i][j] = 0;   // Initialize grid values to 0 (blocked)
        }
    }
    return system;
}

// Function to free the allocated memory for the percolation system
void free_system(PercolationSystem *system) {
    for (int i = 0; i < system->size; i++) {
        free(system->grid[i]);
    }
    free(system->grid);
    free(system);
}

// Function to open a site in the grid
void open_site(PercolationSystem *system, int row, int col) {
    if (row >= 0 && row < system->size && col >= 0 && col < system->size) {
        system->grid[row][col] = 1;  // Mark site as open
    }
}

// Function to display the grid
void display_grid(PercolationSystem *system) {
    printf("Current Grid Status:\n");
    for (int i = 0; i < system->size; i++) {
        for (int j = 0; j < system->size; j++) {
            printf("%d ", system->grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if percolation exists
int percolates(PercolationSystem *system) {
    // Simple depth-first search to check for percolation
    int *visited = malloc(system->size * system->size * sizeof(int));
    for (int i = 0; i < system->size * system->size; i++) {
        visited[i] = 0;  // Initialize visited array
    }

    void dfs(int row, int col) {
        if (row < 0 || row >= system->size || col < 0 || col >= system->size || 
            system->grid[row][col] == 0 || visited[row * system->size + col]) {
            return;
        }
        visited[row * system->size + col] = 1;  // Mark site as visited
        dfs(row + 1, col);  // Down
        dfs(row - 1, col);  // Up
        dfs(row, col + 1);  // Right
        dfs(row, col - 1);  // Left
    }

    for (int col = 0; col < system->size; col++) {
        if (system->grid[0][col] == 1) {  // Start from the top row
            dfs(0, col);
        }
    }

    // Check if any site on the bottom row is visited
    for (int col = 0; col < system->size; col++) {
        if (visited[(system->size - 1) * system->size + col]) {
            free(visited);
            return 1;  // Found a path from top to bottom
        }
    }

    free(visited);
    return 0;  // No percolation
}

// Function to randomly open sites in the percolation system
void random_open_sites(PercolationSystem *system, int num_sites) {
    srand(time(NULL));
    for (int i = 0; i < num_sites; i++) {
        int row = rand() % system->size;
        int col = rand() % system->size;
        open_site(system, row, col);
    }
}

int main() {
    PercolationSystem *system = create_system(GRID_SIZE);
    int num_sites_to_open = 30; // Change this value to vary the density of the opened sites

    random_open_sites(system, num_sites_to_open);
    display_grid(system);

    if (percolates(system)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    free_system(system);
    return 0;
}