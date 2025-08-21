//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char board[20][20] = {{'.', '.', '.', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', '.', '.', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', '.', '.', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', '.', '.', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', '.', '.', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', 'o', 'o', '.'},
                              {'.', '.', '.', '.'},
                              {'.', '.', '.', '.'}};

    int generation = 0;

    while (1)
    {
        system("clear");
        printf("Generation: %d\n", generation);
        for (int r = 0; r < 20; r++)
        {
            for (int c = 0; c < 20; c++)
            {
                printf("%c ", board[r][c]);
            }
            printf("\n");
        }

        int live_cells = 0;
        for (int r = 0; r < 20; r++)
        {
            for (int c = 0; c < 20; c++)
            {
                int neighbours = 0;
                if (board[r - 1][c] == 'o') neighbours++;
                if (board[r + 1][c] == 'o') neighbours++;
                if (board[r][c - 1] == 'o') neighbours++;
                if (board[r][c + 1] == 'o') neighbours++;
                if (board[r - 1][c - 1] == 'o') neighbours++;
                if (board[r - 1][c + 1] == 'o') neighbours++;
                if (board[r + 1][c - 1] == 'o') neighbours++;
                if (board[r + 1][c + 1] == 'o') neighbours++;

                if (board[r][c] == 'o' && neighbours < 2) board[r][c] = '.';
                if (board[r][c] == '.' && neighbours == 3) board[r][c] = 'o';
            }
        }

        generation++;

        if (board[0][0] == 'o') break;
    }

    return 0;
}