//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

// Define the Percolation Matrix
int matrix[MAX_SIZE][MAX_SIZE];

// Function to simulate Percolation
void simulatePercolation()
{
    // Seed the random number generator
    srand(time(NULL));

    // Iterate over the matrix
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            // Probability of a cell being open
            int probability = rand() % 10;

            // If the cell is open, set it to 1
            if (probability < 3)
            {
                matrix[i][j] = 1;
            }
        }
    }
}

// Function to print the matrix
void printMatrix()
{
    // Iterate over the matrix
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            // Print the cell value
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    // Simulate the Percolation
    simulatePercolation();

    // Print the matrix
    printMatrix();

    return 0;
}