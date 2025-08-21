//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int i, j, k, l;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Place some seeds
    board[3][4] = 1;
    board[4][4] = 1;
    board[5][4] = 1;
    board[6][4] = 1;

    // Simulate life
    for (k = 0; k < 10; k++)
    {
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                int neighbors = 0;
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