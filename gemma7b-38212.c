//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, l, m, x, y, z;
    scanf("Enter the number of test cases: ", &n);

    for (i = 0; i < n; i++)
    {
        scanf("Enter the dimensions of the matrix: ", &x, &y);

        int **a = (int **)malloc(x * sizeof(int *));
        for (j = 0; j < x; j++)
            a[j] = (int *)malloc(y * sizeof(int));

        scanf("Enter the elements of the matrix: ", &l);

        for (k = 0; k < l; k++)
        {
            scanf("Enter the elements of the matrix: ", &a[k / y][k % y]);
        }

        int **b = (int **)malloc(x * sizeof(int *));
        for (j = 0; j < x; j++)
            b[j] = (int *)malloc(y * sizeof(int));

        for (k = 0; k < l; k++)
        {
            b[k / y][k % y] = a[k / y][k % y] * 2;
        }

        for (j = 0; j < x; j++)
            free(a[j]);
        free(a);

        for (j = 0; j < x; j++)
            free(b[j]);
        free(b);

        printf("The elements of the matrix after doubling each element of the original matrix: \n");

        for (k = 0; k < l; k++)
        {
            printf("%d ", b[k / y][k % y]);
        }

        printf("\n");
    }

    return 0;
}