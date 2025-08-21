//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    int board[WIDTH][HEIGHT];
    int i, j, k;

    // Initialize the board
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            board[i][j] = 0;
        }
    }

    // Randomly set some cells to alive
    for (k = 0; k < 10; k++)
    {
        i = rand() % WIDTH;
        j = rand() % HEIGHT;
        board[i][j] = 1;
    }

    // Simulate the Game of Life
    for (k = 0; k < 20; k++)
    {
        for (i = 0; i < WIDTH; i++)
        {
            for (j = 0; j < HEIGHT; j++)
            {
                int num_alive = 0;

                // Check the neighbors
                if (i > 0)
                {
                    if (board[i - 1][j] == 1)
                        num_alive++;
                }
                if (i < WIDTH - 1)
                {
                    if (board[i + 1][j] == 1)
                        num_alive++;
                }
                if (j > 0)
                {
                    if (board[i][j - 1] == 1)
                        num_alive++;
                }
                if (j < HEIGHT - 1)
                {
                    if (board[i][j + 1] == 1)
                        num_alive++;
                }

                // Apply the Game of Life rules
                if (board[i][j] == 1 && num_alive < 2)
                    board[i][j] = 0;
                else if (board[i][j] == 0 && num_alive == 3)
                    board[i][j] = 1;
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