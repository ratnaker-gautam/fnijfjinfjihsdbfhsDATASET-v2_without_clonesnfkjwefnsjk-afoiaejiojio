//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
    int board[MAX][MAX] = {{0}};
    int i, j, k, l;

    // Game setup
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;
    board[6][7] = 1;

    // Iterative Game of Life
    for (k = 0; k < 10; k++)
    {
        for (l = 0; l < MAX; l++)
        {
            for (i = 0; i < MAX; i++)
            {
                for (j = 0; j < MAX; j++)
                {
                    int neighbors = 0;

                    // Check number of neighbors
                    if (i > 0) neighbors++;
                    if (i < MAX - 1) neighbors++;
                    if (j > 0) neighbors++;
                    if (j < MAX - 1) neighbors++;

                    // Game of Life rules
                    if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
                    if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
                }
            }
        }

        // Print the board
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Pause for visualization
        sleep(1);
    }

    return 0;
}