//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void game_of_life(int **board, int size)
{
    int i, j, k, l, live_neighbors = 0;
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            live_neighbors = 0;
            for (k = -1; k <= 1; k++)
            {
                for (l = -1; l <= 1; l++)
                {
                    if (k == 0 && l == 0)
                        continue;
                    if (i + k >= 0 && i + k < size && j + l >= 0 && j + l < size && board[i + k][j + l] == 1)
                        live_neighbors++;
                }
            }
            if (board[i][j] == 0 && live_neighbors >= 3)
                board[i][j] = 1;
            else if (board[i][j] == 1 && (live_neighbors < 2 || live_neighbors > 3))
                board[i][j] = 0;
        }
    }
}

int main()
{
    int size = 5;
    int **board = (int **)malloc(size * sizeof(int *));
    for (int i = 0; i < size; i++)
    {
        board[i] = (int *)malloc(size * sizeof(int));
    }

    board[1][1] = board[2][2] = board[2][3] = 1;

    game_of_life(board, size);

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    free(board);

    return 0;
}