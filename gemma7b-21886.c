//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int i, j, k, l, n, m, alive = 0;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Get the number of generations
    printf("Enter the number of generations: ");
    scanf("%d", &n);

    // Create the game loop
    for (k = 0; k < n; k++)
    {
        // Calculate the number of alive neighbors for each cell
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                alive = 0;
                for (l = -1; l <= 1; l++)
                {
                    for (m = -1; m <= 1; m++)
                    {
                        if (board[i + l][j + m] == 1)
                        {
                            alive++;
                        }
                    }
                }

                if (board[i][j] == 1 && alive < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && alive == 3)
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