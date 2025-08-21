//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_PERCOLATION 10

int main()
{
    int board[WIDTH][HEIGHT];
    int i, j, x, y, seed, iteration = 0;
    srand(time(NULL));

    // Initialize the board
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the board
    seed = rand() % MAX_PERCOLATION;
    board[seed][seed] = 1;

    // Percolation iterations
    while (iteration < MAX_PERCOLATION)
    {
        for (x = 0; x < WIDTH; x++)
        {
            for (y = 0; y < HEIGHT; y++)
            {
                if (board[x][y] == 1)
                {
                    // Check the four neighbors
                    if (board[x - 1][y] == 0 && rand() % 2 == 0)
                        board[x - 1][y] = 1;
                    if (board[x + 1][y] == 0 && rand() % 2 == 0)
                        board[x + 1][y] = 1;
                    if (board[x][y - 1] == 0 && rand() % 2 == 0)
                        board[x][y - 1] = 1;
                    if (board[x][y + 1] == 0 && rand() % 2 == 0)
                        board[x][y + 1] = 1;
                }
            }
        }

        iteration++;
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