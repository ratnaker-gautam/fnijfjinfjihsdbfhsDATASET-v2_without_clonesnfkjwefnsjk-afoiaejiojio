//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define PROBABILITY 30 // chance of a site being open (in percentage)

typedef enum { BLOCKED, OPEN } SiteStatus;

typedef struct {
    SiteStatus **grid;
    int **visited;
    int size;
} PercolationSystem;

// Function prototypes
void initializeGrid(PercolationSystem *system);
void printGrid(PercolationSystem *system);
int isSiteOpen(PercolationSystem *system, int row, int col);
void percolate(PercolationSystem *system);
void freeSystem(PercolationSystem *system);

int main() {
    srand(time(NULL));
    
    PercolationSystem system;
    initializeGrid(&system);
    printGrid(&system);
    
    printf("\nStarting percolation process...\n");
    percolate(&system);
    
    freeSystem(&system);
    return 0;
}

void initializeGrid(PercolationSystem *system) {
    system->size = GRID_SIZE;
    system->grid = malloc(system->size * sizeof(SiteStatus *));
    system->visited = malloc(system->size * sizeof(int *));
    
    for (int i = 0; i < system->size; i++) {
        system->grid[i] = malloc(system->size * sizeof(SiteStatus));
        system->visited[i] = malloc(system->size * sizeof(int));
    }

    for (int i = 0; i < system->size; i++) {
        for (int j = 0; j < system->size; j++) {
            system->grid[i][j] = (rand() % 100 < PROBABILITY) ? OPEN : BLOCKED;
            system->visited[i][j] = 0;
        }
    }
}

void printGrid(PercolationSystem *system) {
    for (int i = 0; i < system->size; i++) {
        for (int j = 0; j < system->size; j++) {
            if (system->grid[i][j] == OPEN)
                printf("O "); // Open site
            else
                printf("X "); // Blocked site
        }
        printf("\n");
    }
    printf("\n");
}

int isSiteOpen(PercolationSystem *system, int row, int col) {
    return (row >= 0 && row < system->size && col >= 0 && col < system->size && 
            system->grid[row][col] == OPEN && system->visited[row][col] == 0);
}

void percolate(PercolationSystem *system) {
    // Start percolation from the top row
    for (int col = 0; col < system->size; col++) {
        if (isSiteOpen(system, 0, col)) {
            // Simulate percolation
            percolateRecursive(system, 0, col);
        }
    }
    
    printGrid(system);
}

void percolateRecursive(PercolationSystem *system, int row, int col) {
    // Mark the current site as visited
    system->visited[row][col] = 1;

    // Check for percolation paths in all four directions
    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // Right, Down, Left, Up
    
    for (int i = 0; i < 4; i++) {
        int newRow = row + directions[i][0];
        int newCol = col + directions[i][1];
        
        if (isSiteOpen(system, newRow, newCol)) {
            // Simulate the site being percolated
            system->grid[newRow][newCol] = OPEN;
            percolateRecursive(system, newRow, newCol);
        }
    }
}

void freeSystem(PercolationSystem *system) {
    for (int i = 0; i < system->size; i++) {
        free(system->grid[i]);
        free(system->visited[i]);
    }
    free(system->grid);
    free(system->visited);
}