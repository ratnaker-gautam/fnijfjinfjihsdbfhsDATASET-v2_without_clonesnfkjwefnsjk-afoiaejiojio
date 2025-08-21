//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL;
    int i, j, k, l, m, n;
    int r = 0, c = 0, d = 0;

    a = (int **)malloc(n * sizeof(int *));
    for (i = 0; i < n; i++)
    {
        a[i] = (int *)malloc(m * sizeof(int));
    }

    printf("Enter the number of rows and columns:");
    scanf("%d %d", &r, &c);

    printf("Enter the number of layers:");
    scanf("%d", &d);

    m = r;
    n = c;

    for (k = 0; k < d; k++)
    {
        for (i = 0; i < r; i++)
        {
            for (j = 0; j < c; j++)
            {
                a[i][j] = k;
            }
        }
    }

    for (i = 0; i < r; i++)
    {
        for (j = 0; j < c; j++)
        {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            free(a[i][j]);
        }
        free(a[i]);
    }
    free(a);

    return 0;
}