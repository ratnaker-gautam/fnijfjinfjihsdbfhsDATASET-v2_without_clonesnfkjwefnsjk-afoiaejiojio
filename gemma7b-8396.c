//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 10

void percolate(int **arr, int w, int h)
{
    for (int r = 0; r < h; r++)
    {
        for (int c = 0; c < w; c++)
        {
            if (arr[r][c] == 1)
            {
                int dr = 0, dc = 0;
                if (r > 0 && arr[r - 1][c] == 0)
                    dr = -1;
                if (c > 0 && arr[r][c - 1] == 0)
                    dc = -1;
                if (r < h - 1 && arr[r + 1][c] == 0)
                    dr = 1;
                if (c < w - 1 && arr[r][c + 1] == 0)
                    dc = 1;

                if (dr || dc)
                {
                    arr[r][c] = 0;
                    arr[r + dr][c + dc] = 1;
                }
            }
        }
    }
}

int main()
{
    int **arr = (int **)malloc(MAX_HEIGHT * sizeof(int *));
    for (int r = 0; r < MAX_HEIGHT; r++)
        arr[r] = (int *)malloc(MAX_WIDTH * sizeof(int));

    // Randomly fill the array with 1s
    for (int r = 0; r < MAX_HEIGHT; r++)
    {
        for (int c = 0; c < MAX_WIDTH; c++)
        {
            arr[r][c] = rand() % 2 == 0 ? 1 : 0;
        }
    }

    percolate(arr, MAX_WIDTH, MAX_HEIGHT);

    // Print the percolated array
    for (int r = 0; r < MAX_HEIGHT; r++)
    {
        for (int c = 0; c < MAX_WIDTH; c++)
        {
            printf("%d ", arr[r][c]);
        }
        printf("\n");
    }

    free(arr);

    return 0;
}