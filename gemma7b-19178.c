//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, l, x, y, z;
    scanf("Enter the number of test cases:", &n);
    for(i = 0; i < n; i++)
    {
        scanf("Enter the number of points:", &x);
        int *arr = (int *)malloc(x * sizeof(int));
        for(j = 0; j < x; j++)
        {
            scanf("Enter the coordinates of point %d:", arr[j]);
        }
        scanf("Enter the number of lines:", &y);
        int **mat = (int **)malloc(y * sizeof(int *));
        for(k = 0; k < y; k++)
        {
            mat[k] = (int *)malloc(x * sizeof(int));
            for(l = 0; l < x; l++)
            {
                mat[k][l] = 0;
            }
        }
        for(j = 0; j < x; j++)
        {
            for(k = 0; k < y; k++)
            {
                for(l = 0; l < x; l++)
                {
                    if(arr[j] == mat[k][l])
                    {
                        mat[k][l] = 1;
                    }
                }
            }
        }
        int count = 0;
        for(k = 0; k < y; k++)
        {
            for(l = 0; l < x; l++)
            {
                if(mat[k][l] == 1)
                {
                    count++;
                }
            }
        }
        printf("The number of points that are on the same line as the given points is: %d", count);
        free(arr);
        free(mat);
    }
    return 0;
}