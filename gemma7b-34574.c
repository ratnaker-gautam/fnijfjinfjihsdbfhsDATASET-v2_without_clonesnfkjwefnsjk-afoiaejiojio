//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, l, m, a[100], b[100], c[100], d[100], e[100], f[100], g[100], h[100], i1, i2, i3, i4, i5, i6, i7, i8, i9, i10;

    printf("Enter the number of test cases:");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        printf("Enter the number of items:");
        scanf("%d", &m);

        for(j = 0; j < m; j++)
        {
            printf("Enter the weight of each item:");
            scanf("%d", &a[j]);

            printf("Enter the value of each item:");
            scanf("%d", &b[j]);
        }

        printf("Enter the total weight:");
        scanf("%d", &l);

        for(k = 0; k < l; k++)
        {
            printf("Enter the weight of each bag:");
            scanf("%d", &c[k]);

            printf("Enter the capacity of each bag:");
            scanf("%d", &d[k]);
        }

        i1 = 0;
        i2 = 0;
        i3 = 0;
        i4 = 0;
        i5 = 0;
        i6 = 0;
        i7 = 0;
        i8 = 0;
        i9 = 0;
        i10 = 0;

        for(j = 0; j < m; j++)
        {
            for(k = 0; k < l; k++)
            {
                if(a[j] <= c[k] && b[j] > f[k])
                {
                    f[k] = b[j];
                    g[k] = a[j];
                    i1 = i1 + a[j];
                    i2 = i2 + b[j];
                }
            }
        }

        printf("The maximum value that can be obtained is:");
        printf("%d", i2);

        printf("The total weight that can be accommodated is:");
        printf("%d", i1);
    }

    return 0;
}