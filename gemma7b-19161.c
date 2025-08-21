//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
    int generation = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Create the initial game board
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Play the game for a number of generations
    while (generation < 10)
    {
        // Calculate the next generation of the game board
        for (int i = 0; i < 20; i++)
        {
            for (int j = 0; j < 20; j++)
            {
                int num_neighbors = 0;
                for (int x = -1; x <= 1; x++)
                {
                    for (int y = -1; y <= 1; y++)
                    {
                        if (board[i + x][j + y] == 1)
                        {
                            num_neighbors++;
                        }
                    }
                }
                if (board[i][j] == 1 && num_neighbors < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && num_neighbors == 3)
                {
                    board[i][j] = 1;
                }
            }
        }

        // Print the game board
        for (int i = 0; i < 20; i++)
        {
            for (int j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        generation++;
    }

    return 0;
}