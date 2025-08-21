//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l, r, alive = 0, dead = 0;

    // Initialize the board with random live cells
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate life and death
    for (k = 0; k < 10; k++)
    {
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                alive = 0;
                dead = 0;

                // Check the neighbors
                for (r = -1; r <= 1; r++)
                {
                    for (l = -1; l <= 1; l++)
                    {
                        if (board[i + r][j + l] && board[i + r][j + l] != 2)
                        {
                            alive++;
                        }
                    }
                }

                // Apply the rules of life and death
                if (board[i][j] == 1 && alive < 2)
                {
                    board[i][j] = 2;
                    dead++;
                }
                else if (board[i][j] == 0 && alive == 3)
                {
                    board[i][j] = 1;
                    alive++;
                }
            }
        }

        // Print the board
        printf("Generation %d:\n", k);
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Count the living and dead cells
        printf("Living cells: %d\n", alive);
        printf("Dead cells: %d\n", dead);
    }

    return 0;
}