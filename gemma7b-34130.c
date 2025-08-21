//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j, k, l, generation = 0;

    // Initialize the board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = 0;
        }
    }

    // Create a random pattern
    for (k = 0; k < 10; k++)
    {
        x = rand() % 20;
        y = rand() % 20;
        board[x][y] = 1;
    }

    // Simulate game of life for 10 generations
    for (generation = 0; generation < 10; generation++)
    {
        // Calculate the next generation
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                int neighbors = 0;
                for (l = -1; l <= 1; l++)
                {
                    for (k = -1; k <= 1; k++)
                    {
                        if (board[i + l][j + k] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                if (board[i][j] == 1 && neighbors < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && neighbors == 3)
                {
                    board[i][j] = 1;
                }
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

        printf("Generation %d:\n", generation);
        printf("-----------------------\n");
    }

    return 0;
}