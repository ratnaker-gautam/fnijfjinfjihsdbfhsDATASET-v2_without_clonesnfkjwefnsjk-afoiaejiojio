//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    board[5][5] = 1;
    board[6][6] = 1;
    board[7][7] = 1;

    for (int x = 0; x < 20; x++)
    {
        for (int y = 0; y < 20; y++)
        {
            int neighbors = 0;

            if (x > 0)
            {
                neighbors++;
            }

            if (x < 19)
            {
                neighbors++;
            }

            if (y > 0)
            {
                neighbors++;
            }

            if (y < 19)
            {
                neighbors++;
            }

            if (board[x][y] == 1 && neighbors >= 2)
            {
                board[x][y] = 2;
            }

            if (board[x][y] == 0 && neighbors == 3)
            {
                board[x][y] = 1;
            }
        }
    }

    for (int x = 0; x < 20; x++)
    {
        for (int y = 0; y < 20; y++)
        {
            printf("%d ", board[x][y]);
        }

        printf("\n");
    }

    return 0;
}