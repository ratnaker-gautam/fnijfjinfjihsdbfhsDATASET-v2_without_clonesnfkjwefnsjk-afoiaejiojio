//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j, k, l, r, c, alive = 0, dead = 0;

    // Initialize the game board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = 0;
        }
    }

    // Place the initial seeds
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;

    // Game loop
    for (k = 0; k < 200; k++)
    {
        // Calculate the number of alive neighbors for each cell
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                alive = 0;
                for (i = -1; i <= 1; i++)
                {
                    for (j = -1; j <= 1; j++)
                    {
                        if (board[x + i][y + j] == 1)
                        {
                            alive++;
                        }
                    }
                }

                // Apply the Game of Life rules
                if (board[x][y] == 1)
                {
                    if (alive < 2)
                    {
                        board[x][y] = 0;
                        dead++;
                    }
                }
                else
                {
                    if (alive == 3)
                    {
                        board[x][y] = 1;
                        alive++;
                    }
                }
            }
        }

        // Print the game board
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Print the number of alive and dead cells
        printf("Alive cells: %d\n", alive);
        printf("Dead cells: %d\n", dead);
    }

    return 0;
}