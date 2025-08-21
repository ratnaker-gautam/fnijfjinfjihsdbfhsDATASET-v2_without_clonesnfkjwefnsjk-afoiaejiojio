//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int main()
{
    int **arr = NULL;
    int i, j;

    arr = (int *)malloc(SIZE * SIZE * sizeof(int));
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            arr[i][j] = 0;
        }
    }

    arr[2][2] = 1;
    arr[2][3] = 1;
    arr[3][2] = 1;
    arr[3][3] = 1;

    Percolation(arr);

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    free(arr);

    return 0;
}

void Percolation(int **arr)
{
    int i, j, x, y;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (arr[i][j] == 1)
            {
                for (x = i - 1; x <= i + 1; x++)
                {
                    for (y = j - 1; y <= j + 1; y++)
                    {
                        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && arr[x][y] == 0)
                        {
                            arr[x][y] = 1;
                        }
                    }
                }
            }
        }
    }
}