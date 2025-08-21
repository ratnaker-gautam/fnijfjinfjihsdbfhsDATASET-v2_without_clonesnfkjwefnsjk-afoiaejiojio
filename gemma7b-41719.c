//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20], i, j, k, l, r, c, game_of_life(int **board);

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = 0;
        }
    }

    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;

    game_of_life(board);

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

int game_of_life(int **board)
{
    int i, j, k, l, r, c, live_neighbors(int **board, int i, int j);

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            if (board[i][j] == 1)
            {
                int num_alive = live_neighbors(board, i, j);
                if (num_alive < 2 || num_alive > 3)
                {
                    board[i][j] = 0;
                }
            }
        }
    }

    return 0;
}

int live_neighbors(int **board, int i, int j)
{
    int k, l, r, c, num_alive = 0;

    k = i - 1;
    l = j - 1;
    r = i + 1;
    c = j + 1;

    if (k >= 0 && board[k][j] == 1) num_alive++;
    if (l >= 0 && board[i][l] == 1) num_alive++;
    if (r < 20 && board[r][j] == 1) num_alive++;
    if (c < 20 && board[i][c] == 1) num_alive++;

    return num_alive;
}