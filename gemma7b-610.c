//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j, generation = 0;

    // Initialize the board with random live cells
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Game loop
    while (1)
    {
        // Calculate the number of live neighbors for each cell
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                int neighbors = 0;
                for (x = -1; x <= 1; x++)
                {
                    for (y = -1; y <= 1; y++)
                    {
                        if (board[i + x][j + y] == 1)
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

        // Draw the board
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Increment the generation
        generation++;

        // Check if the game is over
        if (generation == 10)
        {
            break;
        }
    }

    return 0;
}