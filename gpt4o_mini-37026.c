//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCKED 0
#define OPEN 1

typedef struct {
    int **grid;
    int size;
} Percolation;

// Function to create a grid of size n x n
Percolation* createPercolation(int n) {
    Percolation *perc = malloc(sizeof(Percolation));
    perc->size = n;
    perc->grid = malloc(n * sizeof(int*));

    for (int i = 0; i < n; i++) {
        perc->grid[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            perc->grid[i][j] = BLOCKED; // Initialize all cells as blocked
        }
    }
    return perc;
}

// Function to free the allocated memory for the Percolation instance
void freePercolation(Percolation *perc) {
    for (int i = 0; i < perc->size; i++) {
        free(perc->grid[i]);
    }
    free(perc->grid);
    free(perc);
}

// Function to randomly open a cell
void openCell(Percolation *perc, int row, int col) {
    if (row >= 0 && row < perc->size && col >= 0 && col < perc->size) {
        perc->grid[row][col] = OPEN;
    }
}

// Function to print the grid
void printGrid(Percolation *perc) {
    for (int i = 0; i < perc->size; i++) {
        for (int j = 0; j < perc->size; j++) {
            printf("%d ", perc->grid[i][j]);
        }
        printf("\n");
    }
}

// Helper function for checking connectivity (Depth First Search)
int dfs(Percolation *perc, int row, int col, int visited[][perc->size]) {
    if (row < 0 || row >= perc->size || col < 0 || col >= perc->size) {
        return 0; // Out of bounds
    }
    if (perc->grid[row][col] == BLOCKED || visited[row][col]) {
        return 0; // Blocked or already visited
    }
    if (row == perc->size - 1) {
        return 1; // Reached last row
    }

    visited[row][col] = 1; // Mark as visited

    // Explore neighboring cells
    if (dfs(perc, row + 1, col, visited) ||
        dfs(perc, row - 1, col, visited) ||
        dfs(perc, row, col + 1, visited) ||
        dfs(perc, row, col - 1, visited)) {
        return 1; // Connected to bottom
    }

    return 0;
}

// Function to check if the system percolates
int percolates(Percolation *perc) {
    int visited[perc->size][perc->size];
    for (int i = 0; i < perc->size; i++) {
        for (int j = 0; j < perc->size; j++) {
            visited[i][j] = 0; // Reset visit status
        }
    }

    for (int col = 0; col < perc->size; col++) {
        if (perc->grid[0][col] == OPEN && dfs(perc, 0, col, visited)) {
            return 1; // Percolates
        }
    }
    return 0; // Does not percolate
}

// Main simulation function
int main() {
    srand(time(NULL));
    int n, numOpenCells;
    
    printf("Enter grid size (n x n): ");
    scanf("%d", &n);
    
    Percolation *perc = createPercolation(n);
    
    printf("Enter number of cells to open: ");
    scanf("%d", &numOpenCells);

    for (int i = 0; i < numOpenCells; i++) {
        int row = rand() % n;
        int col = rand() % n;
        openCell(perc, row, col);
    }

    printf("Grid State:\n");
    printGrid(perc);

    if (percolates(perc)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    freePercolation(perc);
    
    return 0;
}