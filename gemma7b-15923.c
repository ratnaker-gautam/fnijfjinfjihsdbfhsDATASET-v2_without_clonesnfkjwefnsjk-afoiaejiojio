//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int gen_num = 0;
    int x, y;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the board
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
        // Print the board
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Calculate the next generation
        gen_num++;
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                int num_neighbors = 0;
                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        if (board[x + dx][y + dy] == 1)
                        {
                            num_neighbors++;
                        }
                    }
                }

                if (board[x][y] == 1 && num_neighbors < 2)
                {
                    board[x][y] = 0;
                }
                else if (board[x][y] == 0 && num_neighbors == 3)
                {
                    board[x][y] = 1;
                }
            }
        }

        // Check if the game is over
        if (gen_num > 10)
        {
            break;
        }
    }

    return 0;
}