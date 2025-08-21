//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define NUM_ITERS 1000

int main()
{
    // Declarations
    int board[WIDTH][HEIGHT];
    int x, y, i, j, n, iterations;

    // Initialize the board
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            board[x][y] = 0;
        }
    }

    // Randomly fill the board
    srand(time(NULL));
    for (n = 0; n < 100; n++)
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        board[x][y] = 1;
    }

    // Percolation iterations
    for (iterations = 0; iterations < NUM_ITERS; iterations++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            for (y = 0; y < HEIGHT; y++)
            {
                if (board[x][y] == 1)
                {
                    // Check if the cell is connected to the top
                    if (board[x][0] == 1)
                    {
                        board[x][y] = 2;
                    }

                    // Check if the cell is connected to the right
                    if (board[WIDTH - 1][y] == 1)
                    {
                        board[x][y] = 2;
                    }
                }
            }
        }
    }

    // Print the final board
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}