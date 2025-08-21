//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int i, j;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    board[10][10] = 1;
    board[10][11] = 1;
    board[11][10] = 1;
    board[11][11] = 1;
    board[12][10] = 1;
    board[12][11] = 1;

    // Simulate life
    for (int generation = 0; generation < 20; generation++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                int neighbors = 0;
                if (board[i-1][j] == 1) neighbors++;
                if (board[i+1][j] == 1) neighbors++;
                if (board[i][j-1] == 1) neighbors++;
                if (board[i][j+1] == 1) neighbors++;

                // Apply the Game of Life rules
                if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
                if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
            }
        }
    }

    // Print the final board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}