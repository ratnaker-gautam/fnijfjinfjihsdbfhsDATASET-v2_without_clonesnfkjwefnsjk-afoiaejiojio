//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

int main()
{
    srand(time(0)); // seed random number generator with current time

    int matrix[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            matrix[i][j] = rand() % 100; // generate random integer between 0 and 99
        }
    }

    int transpose[COLS][ROWS];
    for (int i = 0; i < COLS; i++)
    {
        for (int j = 0; j < ROWS; j++)
        {
            transpose[i][j] = matrix[j][i]; // transpose matrix
        }
    }

    int sum[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            sum[i][j] = 0; // initialize sum matrix
            for (int k = 0; k < COLS; k++)
            {
                sum[i][j] += transpose[k][j] * matrix[i][k]; // calculate sum of rows
            }
        }
    }

    printf("Matrix:\n");
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }

    printf("\nTranspose:\n");
    for (int i = 0; i < COLS; i++)
    {
        for (int j = 0; j < ROWS; j++)
        {
            printf("%5d", transpose[i][j]);
        }
        printf("\n");
    }

    printf("\nSum:\n");
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%5d", sum[i][j]);
        }
        printf("\n");
    }

    return 0;
}