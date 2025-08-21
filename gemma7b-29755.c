//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE];
    int i, j, k, l, generation = 0;

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Create a random pattern
    for (k = 0; k < 10; k++)
    {
        i = rand() % BOARD_SIZE;
        j = rand() % BOARD_SIZE;
        board[i][j] = 1;
    }

    // Game loop
    while (generation < 10)
    {
        for (k = 0; k < BOARD_SIZE; k++)
        {
            for (l = 0; l < BOARD_SIZE; l++)
            {
                int neighbors = 0;

                // Count the number of neighbors
                if (board[k-1][l] == 1) neighbors++;
                if (board[k+1][l] == 1) neighbors++;
                if (board[k][l-1] == 1) neighbors++;
                if (board[k][l+1] == 1) neighbors++;

                // Apply the Game of Life rules
                if (board[k][l] == 1 && neighbors < 2) board[k][l] = 0;
                if (board[k][l] == 0 && neighbors == 3) board[k][l] = 1;
            }
        }

        generation++;
    }

    // Print the final board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}