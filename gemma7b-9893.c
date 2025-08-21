//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, gen, i, j, k, l;

    // Initializing the Game of Life board with random cells
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Iterating over the generations
    for (gen = 0; gen < 10; gen++)
    {
        // Calculating the number of neighbors for each cell
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                k = 0;
                l = -1;
                while (l++ < 3)
                {
                    if (board[x - 1][y] && board[x - 1][y] != 0) k++;
                    if (board[x + 1][y] && board[x + 1][y] != 0) k++;
                    if (board[x][y - 1] && board[x][y - 1] != 0) k++;
                    if (board[x][y + 1] && board[x][y + 1] != 0) k++;
                }
                if (board[x][y] == 0 && k == 3) board[x][y] = 1;
                else if (board[x][y] == 1 && (k < 2 || k > 3)) board[x][y] = 0;
            }
        }

        // Displaying the board
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }
    }

    return 0;
}