//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define the number of rows and columns
    int rows = 10;
    int cols = 10;

    // Create a 2D array to store the pattern
    int pattern[rows][cols];

    // Initialize the array with zeros
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            pattern[i][j] = 0;
        }
    }

    // Set the boundary conditions
    for (int i = 0; i < rows; i++)
    {
        pattern[i][0] = 1;
        pattern[i][cols - 1] = 1;
    }
    for (int j = 0; j < cols; j++)
    {
        pattern[0][j] = 1;
        pattern[rows - 1][j] = 1;
    }

    // Fill the remaining cells with the appropriate values
    for (int i = 1; i < rows - 1; i++)
    {
        for (int j = 1; j < cols - 1; j++)
        {
            pattern[i][j] = pattern[i - 1][j] + pattern[i][j - 1];
        }
    }

    // Print the pattern
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%d ", pattern[i][j]);
        }
        printf("\n");
    }

    return 0;
}