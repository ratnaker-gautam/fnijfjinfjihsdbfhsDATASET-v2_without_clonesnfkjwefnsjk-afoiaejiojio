//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Create a 2D array to store the game board
    int board[5][5] = {{0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 1, 1, 0},
                           {0, 0, 0, 0, 0}};

    // Initialize the game board
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            board[r][c] = 0;
        }
    }

    // Place the initial cells
    board[2][2] = 1;
    board[2][3] = 1;
    board[3][2] = 1;
    board[3][3] = 1;

    // Run the game for 20 generations
    for (int g = 0; g < 20; g++)
    {
        // Calculate the next generation of cells
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                int numNeighbors = 0;
                // Check the number of neighbors for each cell
                if (board[r-1][c] == 1) numNeighbors++;
                if (board[r+1][c] == 1) numNeighbors++;
                if (board[r][c-1] == 1) numNeighbors++;
                if (board[r][c+1] == 1) numNeighbors++;

                // Apply the Game of Life rules
                if (board[r][c] == 1 && numNeighbors < 2) board[r][c] = 0;
                if (board[r][c] == 0 && numNeighbors == 3) board[r][c] = 1;
            }
        }
    }

    // Print the final game board
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    return 0;
}