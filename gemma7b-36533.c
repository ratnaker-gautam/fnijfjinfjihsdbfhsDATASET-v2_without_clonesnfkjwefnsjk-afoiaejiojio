//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
    int board[MAX][MAX];
    int i, j, k, l;

    // Initialize the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    for (k = 0; k < MAX; k++)
    {
        for (l = 0; l < MAX; l++)
        {
            board[k][l] = rand() % 2;
        }
    }

    // Display the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate the Game of Life
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            int neighbors = 0;
            for (k = -1; k <= 1; k++)
            {
                for (l = -1; l <= 1; l++)
                {
                    if (board[i + k][j + l] && board[i + k][j + l] != 0)
                    {
                        neighbors++;
                    }
                }
            }

            if (board[i][j] == 0 && neighbors == 3)
            {
                board[i][j] = 1;
            }
            else if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3))
            {
                board[i][j] = 0;
            }
        }
    }

    // Display the updated board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}