//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 4
#define COL 4

int main() 
{
    int i, j, sum = 0;
    int matrix1[ROW][COL] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int matrix2[ROW][COL] = {{1, 2}, {3, 4}};
    int multiply[ROW][COL];

    printf("Matrix 1:\n");
    for (i = 0; i < ROW; i++) 
    {
        for (j = 0; j < COL; j++) 
        {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix 2:\n");
    for (i = 0; i < ROW; i++) 
    {
        for (j = 0; j < COL; j++) 
        {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < ROW; i++) 
    {
        for (j = 0; j < COL; j++) 
        {
            for (int k = 0; k < COL; k++) 
            {
                sum += matrix1[i][k] * matrix2[k][j];
            }
            multiply[i][j] = sum;
            sum = 0;
        }
    }

    printf("\nMultiplication of matrices:\n");
    for (i = 0; i < ROW; i++) 
    {
        for (j = 0; j < COL; j++) 
        {
            printf("%d ", multiply[i][j]);
        }
        printf("\n");
    }

    return 0;
}