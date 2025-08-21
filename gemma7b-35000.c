//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>

// Define the Percolation System
#define NUM_ROWS 10
#define NUM_COLS 10

// Define the Percolation Array
int percolations[NUM_ROWS][NUM_COLS];

// Function to simulate Percolation
void simulatePercolation()
{
    // Iterate over the array
    for (int r = 0; r < NUM_ROWS; r++)
    {
        for (int c = 0; c < NUM_COLS; c++)
        {
            // If the cell is wet and its neighbors are wet, then it becomes wet
            if (percolations[r][c] && (percolations[r-1][c] || percolations[r+1][c] || percolations[r][c-1] || percolations[r][c+1]))
            {
                percolations[r][c] = 1;
            }
        }
    }
}

int main()
{
    // Initialize the Percolation Array
    for (int r = 0; r < NUM_ROWS; r++)
    {
        for (int c = 0; c < NUM_COLS; c++)
        {
            percolations[r][c] = 0;
        }
    }

    // Create a random pattern of wet cells
    percolations[2][3] = 1;
    percolations[3][5] = 1;
    percolations[4][2] = 1;

    // Simulate Percolation
    simulatePercolation();

    // Print the final Percolation Array
    for (int r = 0; r < NUM_ROWS; r++)
    {
        for (int c = 0; c < NUM_COLS; c++)
        {
            printf("%d ", percolations[r][c]);
        }
        printf("\n");
    }

    return 0;
}