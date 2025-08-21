//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    int board[20][20] = {{0}};
    int x, y, z, i, j, k, l;

    // Seed the random number generator
    srand(time(NULL));

    // Create a random board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Print the board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate the Game of Life
    for (k = 0; k < 10; k++)
    {
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                z = 0;
                l = 0;
                // Count the number of neighbors
                for (x = -1; x <= 1; x++)
                {
                    for (y = -1; y <= 1; y++)
                    {
                        if (board[i + x][j + y] && (x || y))
                        {
                            z++;
                        }
                    }
                }

                // Apply the Game of Life rules
                if (board[i][j] == 1 && z < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && z == 3)
                {
                    board[i][j] = 1;
                }
            }
        }

        // Print the board
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}