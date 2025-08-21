//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void play_bingo(int **board, int size, int num)
{
    int i, j, k, l, win = 0;
    system("clear");
    printf("Bingo Card:\n");
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("\nNumber Drawn: %d", num);

    for (k = 0; k < size; k++)
    {
        for (l = 0; l < size; l++)
        {
            if (board[k][l] == num)
            {
                board[k][l] = -1;
                win = 1;
            }
        }
    }

    if (win)
    {
        printf("\nYou Won!!!");
    }
    else
    {
        play_bingo(board, size, ++num);
    }
}

int main()
{
    int board[5][5] = {{1, 2, 3, 4, 5},
                           {6, 7, 8, 9, 10},
                           {11, 12, 13, 14, 15},
                           {16, 17, 18, 19, 20},
                           {21, 22, 23, 24, 25}};

    play_bingo(board, 5, 1);

    return 0;
}