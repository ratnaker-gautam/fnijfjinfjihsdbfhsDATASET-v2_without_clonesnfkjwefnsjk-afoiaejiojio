//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, z, i, j, k, l, m, n, t = 0;

    // Initialize the game board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Create a random pattern
    for (i = 0; i < 100; i++)
    {
        x = rand() % 20;
        y = rand() % 20;
        board[x][y] = 1;
    }

    // Simulate the game of life
    while (t++ < 100)
    {
        // Calculate the number of neighbors for each cell
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                n = 0;
                for (i = -1; i <= 1; i++)
                {
                    for (j = -1; j <= 1; j++)
                    {
                        if (board[x + i][y + j] == 1)
                        {
                            n++;
                        }
                    }
                }

                // Apply the rules of life
                if (board[x][y] == 1 && n < 2)
                {
                    board[x][y] = 0;
                }
                else if (board[x][y] == 0 && n == 3)
                {
                    board[x][y] = 1;
                }
            }
        }

        // Print the game board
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