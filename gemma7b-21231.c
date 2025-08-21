//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, l, m, a[100], b[100], c[100], d[100], e[100];
    printf("Enter the number of test cases:");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter the number of vertices:");
        scanf("%d", &m);

        printf("Enter the adjacency list:");
        for (j = 0; j < m; j++)
        {
            scanf("%d", &a[j]);
        }

        printf("Enter the list of edge weights:");
        for (k = 0; k < m; k++)
        {
            scanf("%d", &b[k]);
        }

        k = 0;
        l = 0;
        for (j = 0; j < m; j++)
        {
            c[j] = a[j] - k;
            k = a[j];
            l = b[j];
        }

        for (j = 0; j < m; j++)
        {
            d[j] = c[j] + l;
        }

        printf("The distances are:");
        for (i = 0; i < m; i++)
        {
            printf("%d ", d[i]);
        }

        printf("\n");
    }

    return 0;
}