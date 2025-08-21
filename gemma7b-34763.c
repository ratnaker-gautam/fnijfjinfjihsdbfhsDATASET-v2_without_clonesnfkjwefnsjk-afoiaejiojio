//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdlib.h>
#include <stdio.h>

int main()
{
    int **arr = NULL;
    int n = 10;
    int m = 10;

    arr = (int **)malloc(n * sizeof(int *) + m * sizeof(int));
    for(int i = 0; i < n; i++)
    {
        arr[i] = (int *)malloc(m * sizeof(int));
    }

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            arr[i][j] = rand() % 2;
        }
    }

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            if(arr[i][j] == 1)
            {
                arr[i][j] = 0;
                spread(arr, n, m, i, j);
            }
        }
    }

    free(arr);

    return 0;
}

void spread(int **arr, int n, int m, int i, int j)
{
    if(arr[i][j] == 0)
    {
        arr[i][j] = 1;
        if(i > 0) spread(arr, n, m, i - 1, j);
        if(i < n - 1) spread(arr, n, m, i + 1, j);
        if(j > 0) spread(arr, n, m, i, j - 1);
        if(j < m - 1) spread(arr, n, m, i, j + 1);
    }
}