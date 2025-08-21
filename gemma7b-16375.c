//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j, gen = 0;

    // Initialize the board with random values
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Game loop
    while (1)
    {
        gen++;

        // Calculate the number of neighbors for each cell
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                int neighbors = 0;
                for (i = -1; i <= 1; i++)
                {
                    for (j = -1; j <= 1; j++)
                    {
                        if (board[x + i][y + j] && board[x + i][y + j] != board[x][y])
                        {
                            neighbors++;
                        }
                    }
                }

                // Update the cell's state
                if (board[x][y] == 0 && neighbors == 3)
                {
                    board[x][y] = 1;
                }
                else if (board[x][y] == 1 && (neighbors < 2 || neighbors > 3))
                {
                    board[x][y] = 0;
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

        // Check if the game is over
        if (gen >= 10)
        {
            break;
        }
    }

    return 0;
}