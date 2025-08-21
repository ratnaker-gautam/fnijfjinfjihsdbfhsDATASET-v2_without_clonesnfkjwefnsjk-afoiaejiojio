//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    int board[WIDTH][HEIGHT];
    int i, j, k, l;

    // Initialize the board with random values
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate the game of life for 20 generations
    for (k = 0; k < 20; k++)
    {
        for (i = 0; i < WIDTH; i++)
        {
            for (j = 0; j < HEIGHT; j++)
            {
                int neighbors = 0;

                // Count the number of neighbors
                for (l = -1; l <= 1; l++)
                {
                    for (int m = -1; m <= 1; m++)
                    {
                        if (board[i + l][j + m] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                // Apply the rules of survival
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
    }

    // Print the final board
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}