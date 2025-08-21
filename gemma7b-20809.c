//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, n, m, i, j, seed;

    // Seed the random number generator
    seed = time(NULL);
    srand(seed);

    // Create a random board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Print the board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (n = 0; n < 10; n++)
    {
        for (m = 0; m < 20; m++)
        {
            for (i = 0; i < 20; i++)
            {
                for (j = 0; j < 20; j++)
                {
                    int neighbors = 0;

                    // Count the number of neighbors
                    if (board[i-1][j] == 1) neighbors++;
                    if (board[i+1][j] == 1) neighbors++;
                    if (board[i][j-1] == 1) neighbors++;
                    if (board[i][j+1] == 1) neighbors++;

                    // Apply the rules of life
                    if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
                    if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
                }
            }
        }

        // Print the updated board
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }
    }

    return 0;
}