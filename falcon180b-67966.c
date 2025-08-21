//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main()
{
    int i, j;
    int matrix1[SIZE][SIZE], matrix2[SIZE][SIZE], sum_matrix[SIZE][SIZE];
    char choice;

    srand(time(0));

    // Initialize matrices with random numbers
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            matrix1[i][j] = rand() % 100;
            matrix2[i][j] = rand() % 100;
        }
    }

    // Display matrices
    printf("Matrix 1:\n");
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix 2:\n");
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }

    // Ask user for operation
    printf("\nEnter the operation you want to perform (A for addition, M for multiplication): ");
    scanf("%c", &choice);

    // Perform operation
    switch (choice)
    {
        case 'A':
        case 'a':
            for (i = 0; i < SIZE; i++)
            {
                for (j = 0; j < SIZE; j++)
                {
                    sum_matrix[i][j] = matrix1[i][j] + matrix2[i][j];
                }
            }
            printf("\nThe sum of the matrices is:\n");
            for (i = 0; i < SIZE; i++)
            {
                for (j = 0; j < SIZE; j++)
                {
                    printf("%d ", sum_matrix[i][j]);
                }
                printf("\n");
            }
            break;

        case 'M':
        case'm':
            for (i = 0; i < SIZE; i++)
            {
                for (j = 0; j < SIZE; j++)
                {
                    sum_matrix[i][j] = 0;
                    for (int k = 0; k < SIZE; k++)
                    {
                        sum_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
                    }
                }
            }
            printf("\nThe product of the matrices is:\n");
            for (i = 0; i < SIZE; i++)
            {
                for (j = 0; j < SIZE; j++)
                {
                    printf("%d ", sum_matrix[i][j]);
                }
                printf("\n");
            }
            break;

        default:
            printf("\nInvalid operation!");
            break;
    }

    return 0;
}