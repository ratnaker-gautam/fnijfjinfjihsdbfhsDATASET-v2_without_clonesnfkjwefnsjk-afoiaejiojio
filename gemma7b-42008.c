//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>

int main()
{
    int board[20][20] = {0};
    int x, y;

    // Initialize the board with some random live cells
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Simulate life for a few generations
    for (int gen = 0; gen < 10; gen++)
    {
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                int num_live_neighbors = 0;
                // Count the number of live neighbors
                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        if (board[x + dx][y + dy] == 1)
                        {
                            num_live_neighbors++;
                        }
                    }
                }

                // Apply the Game of Life rules
                if (board[x][y] == 1 && num_live_neighbors < 2)
                {
                    board[x][y] = 0;
                }
                else if (board[x][y] == 0 && num_live_neighbors == 3)
                {
                    board[x][y] = 1;
                }
            }
        }
    }

    // Print the final board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}