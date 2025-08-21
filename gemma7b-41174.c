//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIM 10

int main()
{
    int board[DIM][DIM] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 1, 1, 0, 0, 0, 1, 0, 0},
                              {0, 0, 1, 1, 1, 0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int i, j, k, l, alive = 0, sum = 0;
    time_t t;

    srand(time(NULL));

    for (k = 0; k < DIM; k++)
    {
        for (l = 0; l < DIM; l++)
        {
            if (board[k][l] == 1)
            {
                alive++;
            }
        }
    }

    printf("Initial number of alive cells: %d\n", alive);

    t = time(NULL);
    while (time(NULL) - t < 10)
    {
        for (i = 0; i < DIM; i++)
        {
            for (j = 0; j < DIM; j++)
            {
                sum = 0;
                for (k = -1; k <= 1; k++)
                {
                    for (l = -1; l <= 1; l++)
                    {
                        if (board[i + k][j + l] == 1)
                        {
                            sum++;
                        }
                    }
                }

                if (board[i][j] == 1 && sum < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && sum == 2)
                {
                    board[i][j] = 1;
                }
            }
        }

        alive = 0;
        for (k = 0; k < DIM; k++)
        {
            for (l = 0; l < DIM; l++)
            {
                if (board[k][l] == 1)
                {
                    alive++;
                }
            }
        }

        printf("Number of alive cells at iteration %d: %d\n", time(NULL) - t, alive);
    }

    return 0;
}