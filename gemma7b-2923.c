//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 10

#define DOWN 0
#define RIGHT 1
#define UP 2
#define LEFT 3

int main()
{
    int board[WIDTH][HEIGHT];
    int i, j, x, y, direction, seed;

    // Initialize the board
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            board[i][j] = 0;
        }
    }

    // Generate the seed
    seed = rand() % 100;

    // Percolation
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            if (board[x][y] == 0)
            {
                direction = rand() % 4;

                switch (direction)
                {
                    case DOWN:
                        if (board[x][y - 1] == 1)
                        {
                            board[x][y] = 1;
                        }
                        break;
                    case RIGHT:
                        if (board[x + 1][y] == 1)
                        {
                            board[x][y] = 1;
                        }
                        break;
                    case UP:
                        if (board[x][y + 1] == 1)
                        {
                            board[x][y] = 1;
                        }
                        break;
                    case LEFT:
                        if (board[x - 1][y] == 1)
                        {
                            board[x][y] = 1;
                        }
                        break;
                }
            }
        }
    }

    // Print the board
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