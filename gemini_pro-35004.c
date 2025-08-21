//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: lively
// Hey there, I'm your trusty Percolation Simulator!

#include <stdlib.h>
#include <stdio.h>

// Grid settings
#define GRID_SIZE 20
#define NUM_CELLS (GRID_SIZE * GRID_SIZE)

// Grid statuses
typedef enum {
    BLOCKED, // No party here!
    OPEN    // Let's connect!
} CellStatus;

// Grid of statuses
CellStatus grid[NUM_CELLS];

// How many cells are open?
int numOpenCells = 0;

// Check if a cell is open
int isCellOpen(int row, int col) {
    return grid[row * GRID_SIZE + col] == OPEN;
}

// Open a cell and its neighbors
void openCell(int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        return; // Don't go out of bounds!
    }

    // Check if it's already open
    if (grid[row * GRID_SIZE + col] == OPEN) {
        return;
    }

    // Open the cell and tally it up
    grid[row * GRID_SIZE + col] = OPEN;
    numOpenCells++;

    // Open its neighbors too, if they're not blocked
    openCell(row - 1, col);
    openCell(row + 1, col);
    openCell(row, col - 1);
    openCell(row, col + 1);
}

// Shuffle the cell indices
void shuffleIndices(int* indices) {
    for (int i = 0; i < NUM_CELLS; i++) {
        int swapIndex = rand() % NUM_CELLS;
        int temp = indices[i];
        indices[i] = indices[swapIndex];
        indices[swapIndex] = temp;
    }
}

// Simulate percolation
int percolate() {
    // Initialize the grid
    for (int i = 0; i < NUM_CELLS; i++) {
        grid[i] = BLOCKED;
    }

    // Shuffle the cell indices
    int indices[NUM_CELLS];
    for (int i = 0; i < NUM_CELLS; i++) {
        indices[i] = i;
    }
    shuffleIndices(indices);

    // Open cells in random order
    for (int i = 0; i < NUM_CELLS; i++) {
        int index = indices[i];
        int row = index / GRID_SIZE;
        int col = index % GRID_SIZE;

        openCell(row, col);

        // Check for percolation
        if (numOpenCells >= GRID_SIZE) { // Yay, we're connected!
            for (int r = 0; r < GRID_SIZE; r++) {
                for (int c = 0; c < GRID_SIZE; c++) {
                    if (isCellOpen(r, c)) {
                        printf("(%d, %d) ", r, c); // Show the open cells
                    } else {
                        printf("  "); // Blocked cells are shown as whitespace
                    }
                }
                printf("\n"); // New line for each row
            }

            return 1; // Percolation confirmed!
        }
    }

    return 0; // No luck this time
}

// Main function
int main() {
    // Let's get the party started!
    srand(time(NULL)); // Seed the random number generator
    printf("Percolation Simulator v1.0\n\n");

    // Simulate until we percolate
    while (!percolate()) {}

    // We're connected!
    printf("\nWe're connected!\n\n");

    return 0; // Mission accomplished!
}