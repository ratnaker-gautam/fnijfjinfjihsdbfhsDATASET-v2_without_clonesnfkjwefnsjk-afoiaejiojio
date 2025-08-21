//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: careful
#include <stdio.h>

int main()
{
    // Declare and initialize variables
    int n = 5;
    int i, j, k;

    // Declare and initialize arrays
    int A[n][n], B[n][n], C[n][n];

    // Initialize arrays with some data
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            A[i][j] = 0;
            B[i][j] = 0;
            C[i][j] = 0;
        }
    }

    // Perform some operations
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            A[i][j] = i + j;
            B[i][j] = i * j;
            C[i][j] = A[i][j] + B[i][j];
        }
    }

    // Print the result
    printf("Matrix A:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }
    printf("\nMatrix B:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%d ", B[i][j]);
        }
        printf("\n");
    }
    printf("\nMatrix C:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }
    return 0;
}