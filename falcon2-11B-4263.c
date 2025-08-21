//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Function to print a matrix in a spiral order
void printMatrix(int matrix[], int m, int n)
{
    int i, j;
    int r = 0, c = 0;

    while (r < m && c < n)
    {
        for (i = c; i < n; i++)
            printf("%d ", matrix[r * n + i]);

        for (j = r + 1; j < m; j++)
            printf("%d ", matrix[j * n + c]);

        if (r < m - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[r * n + i]);

            for (j = r + 1; j < m; j++)
                printf("%d ", matrix[j * n + c]);
        }

        if (c < n - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[i * n + r]);

            for (j = c + 1; j < n; j++)
                printf("%d ", matrix[r * n + j]);
        }

        r++;
        c++;
    }
}

// Function to print a matrix in a spiral order
void printMatrix2(int matrix[], int m, int n)
{
    int i, j;
    int r = 0, c = 0;

    while (r < m && c < n)
    {
        for (i = c; i < n; i++)
            printf("%d ", matrix[r * n + i]);

        for (j = r + 1; j < m; j++)
            printf("%d ", matrix[j * n + c]);

        if (r < m - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[r * n + i]);

            for (j = r + 1; j < m; j++)
                printf("%d ", matrix[j * n + c]);
        }

        if (c < n - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[i * n + r]);

            for (j = c + 1; j < n; j++)
                printf("%d ", matrix[r * n + j]);
        }

        r++;
        c++;
    }
}

// Function to print a matrix in a spiral order
void printMatrix3(int matrix[], int m, int n)
{
    int i, j;
    int r = 0, c = 0;

    while (r < m && c < n)
    {
        for (i = c; i < n; i++)
            printf("%d ", matrix[r * n + i]);

        for (j = r + 1; j < m; j++)
            printf("%d ", matrix[j * n + c]);

        if (r < m - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[r * n + i]);

            for (j = r + 1; j < m; j++)
                printf("%d ", matrix[j * n + c]);
        }

        if (c < n - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[i * n + r]);

            for (j = c + 1; j < n; j++)
                printf("%d ", matrix[r * n + j]);
        }

        r++;
        c++;
    }
}

// Function to print a matrix in a spiral order
void printMatrix4(int matrix[], int m, int n)
{
    int i, j;
    int r = 0, c = 0;

    while (r < m && c < n)
    {
        for (i = c; i < n; i++)
            printf("%d ", matrix[r * n + i]);

        for (j = r + 1; j < m; j++)
            printf("%d ", matrix[j * n + c]);

        if (r < m - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[r * n + i]);

            for (j = r + 1; j < m; j++)
                printf("%d ", matrix[j * n + c]);
        }

        if (c < n - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[i * n + r]);

            for (j = c + 1; j < n; j++)
                printf("%d ", matrix[r * n + j]);
        }

        r++;
        c++;
    }
}

// Function to print a matrix in a spiral order
void printMatrix5(int matrix[], int m, int n)
{
    int i, j;
    int r = 0, c = 0;

    while (r < m && c < n)
    {
        for (i = c; i < n; i++)
            printf("%d ", matrix[r * n + i]);

        for (j = r + 1; j < m; j++)
            printf("%d ", matrix[j * n + c]);

        if (r < m - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[r * n + i]);

            for (j = r + 1; j < m; j++)
                printf("%d ", matrix[j * n + c]);
        }

        if (c < n - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[i * n + r]);

            for (j = c + 1; j < n; j++)
                printf("%d ", matrix[r * n + j]);
        }

        r++;
        c++;
    }
}

// Function to print a matrix in a spiral order
void printMatrix6(int matrix[], int m, int n)
{
    int i, j;
    int r = 0, c = 0;

    while (r < m && c < n)
    {
        for (i = c; i < n; i++)
            printf("%d ", matrix[r * n + i]);

        for (j = r + 1; j < m; j++)
            printf("%d ", matrix[j * n + c]);

        if (r < m - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[r * n + i]);

            for (j = r + 1; j < m; j++)
                printf("%d ", matrix[j * n + c]);
        }

        if (c < n - 1)
        {
            for (i = n - 1; i > c; i--)
                printf("%d ", matrix[i * n + r]);

            for (j = c + 1; j < n; j++)
                printf("%d ", matrix[r * n + j]);
        }

        r++;
        c++;
    }
}

int main()
{
    int m, n, matrix[100][100];
    int i, j, k, choice, col;

    printf("Enter the number of rows: ");
    scanf("%d", &m);

    printf("Enter the number of columns: ");
    scanf("%d", &n);

    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("Enter element (%d, %d): ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }

    printf("1. Print matrix in spiral order\n2. Print matrix in spiral order 2\n3. Print matrix in spiral order 3\n4. Print matrix in spiral order 4\n5. Print matrix in spiral order 5\n6. Print matrix in spiral order 6\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printMatrix(matrix, m, n);
            break;
        case 2:
            printMatrix2(matrix, m, n);
            break;
        case 3:
            printMatrix3(matrix, m, n);
            break;
        case 4:
            printMatrix4(matrix, m, n);
            break;
        case 5:
            printMatrix5(matrix, m, n);
            break;
        case 6:
            printMatrix6(matrix, m, n);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }

    return 0;
}