//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j;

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

    // Simulate the game of life
    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            int neighbors = 0;
            for (i = -1; i <= 1; i++)
            {
                for (j = -1; j <= 1; j++)
                {
                    if (board[i][j] && (i != x || j != y))
                    {
                        neighbors++;
                    }
                }
            }

            if (board[x][y] == 1 && neighbors < 2)
            {
                board[x][y] = 0;
            }
            else if (board[x][y] == 0 && neighbors == 3)
            {
                board[x][y] = 1;
            }
        }
    }

    // Print the final board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}