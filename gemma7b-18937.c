//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[20][20] = {{0}};
    int i, j, k, l, r, c, n, m, seed;

    // Seed the random number generator
    seed = time(NULL);
    srand(seed);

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

    // Calculate the number of neighbors for each cell
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            n = 0;
            r = i - 1;
            c = j - 1;
            while (r <= i + 1 && c <= j + 1)
            {
                if (board[r][c] == 1)
                {
                    n++;
                }
                r++;
                c++;
            }
            board[i][j] = n;
        }
    }

    // Apply the Game of Life rules
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            if (board[i][j] == 0 && board[i][j] < 2)
            {
                board[i][j] = 1;
            }
            else if (board[i][j] == 1 && board[i][j] > 3)
            {
                board[i][j] = 0;
            }
        }
    }

    // Print the updated board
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