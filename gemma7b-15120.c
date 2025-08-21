//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int i, j, k, l, r, c, x, y;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Randomly set some cells to alive
    srand(time(NULL));
    for (k = 0; k < 20; k++)
    {
        x = rand() % MAX_SIZE;
        y = rand() % MAX_SIZE;
        board[x][y] = 1;
    }

    // Display the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate life
    for (l = 0; l < 5; l++)
    {
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                r = 0;
                c = 0;
                for (k = -1; k <= 1; k++)
                {
                    for (x = -1; x <= 1; x++)
                    {
                        if (board[i + k][j + x] == 1)
                        {
                            r++;
                            c++;
                        }
                    }
                }
                if (board[i][j] == 1 && r < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && r == 3)
                {
                    board[i][j] = 1;
                }
            }
        }
    }

    // Display the final board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}