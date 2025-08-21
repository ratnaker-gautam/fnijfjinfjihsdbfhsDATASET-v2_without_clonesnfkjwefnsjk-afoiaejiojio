//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define DIM 50

int main()
{
    int **arr = (int **)malloc(DIM * sizeof(int *)), i, j;
    for (i = 0; i < DIM; i++)
    {
        arr[i] = (int *)malloc(DIM * sizeof(int));
    }

    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            arr[i][j] = 0;
        }
    }

    arr[25][25] = 1;

    percolation(arr);

    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            printf("%d ", arr[i][j]);
        }
    }

    free(arr);

    return 0;
}

void percolation(int **arr)
{
    int i, j, x, y;

    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            if (arr[i][j] == 1)
            {
                x = i + 1;
                y = j + 1;

                if (x < DIM && arr[x][j] == 0)
                {
                    arr[x][j] = 1;
                }

                x = i - 1;
                if (x >= 0 && arr[x][j] == 0)
                {
                    arr[x][j] = 1;
                }

                y = j + 1;
                if (y < DIM && arr[i][y] == 0)
                {
                    arr[i][y] = 1;
                }

                y = j - 1;
                if (y >= 0 && arr[i][y] == 0)
                {
                    arr[i][y] = 1;
                }
            }
        }
    }
}