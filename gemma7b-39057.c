//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int i, j, k, l, r, c;

    // Initialize the board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    for (k = 0; k < 10; k++)
    {
        r = rand() % 20;
        l = rand() % 20;
        board[r][l] = 1;
    }

    // Print the initial board
    printf("Initial board:\n");
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate Game of Life
    for (c = 0; c < 10; c++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                int neighbors = 0;
                for (k = -1; k <= 1; k++)
                {
                    for (l = -1; l <= 1; l++)
                    {
                        if (board[i + k][j + l] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                // Apply the Game of Life rules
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

        // Print the updated board
        printf("Updated board at iteration %d:\n", c);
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