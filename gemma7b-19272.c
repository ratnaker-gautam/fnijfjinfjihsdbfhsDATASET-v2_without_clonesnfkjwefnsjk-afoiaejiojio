//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main() {
    int a[5][5], b[5][5], c[5][5], d[5][5], e[5][5], f[5][5];
    int i, j, k, l, m, n, o, p, q;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            a[i][j] = 0;
            b[i][j] = 0;
            c[i][j] = 0;
            d[i][j] = 0;
            e[i][j] = 0;
            f[i][j] = 0;
        }
    }

    printf("Enter the dimensions of the matrices:");
    scanf("%d %d", &m, &n);

    printf("Enter the elements of matrix A:");
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    printf("Enter the elements of matrix B:");
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &b[i][j]);
        }
    }

    printf("Performing matrix operations:");

    c[m][n] = 0;
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k++) {
                for (l = 0; l < m; l++) {
                    c[i][j] += a[l][k] * b[k][j];
                }
            }
        }
    }

    printf("The product of matrices A and B is:");
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    return 0;
}