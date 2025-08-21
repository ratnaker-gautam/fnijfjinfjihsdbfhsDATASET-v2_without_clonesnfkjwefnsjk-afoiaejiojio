//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROW 3
#define COL 3

void create_matrix(int matrix[ROW][COL])
{
    int i, j;
    for(i=0; i<ROW; i++)
    {
        for(j=0; j<COL; j++)
        {
            matrix[i][j] = rand() % 10; // fill the matrix with random values between 0 and 9
        }
    }
}

void print_matrix(int matrix[ROW][COL])
{
    int i, j;
    for(i=0; i<ROW; i++)
    {
        for(j=0; j<COL; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void add_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int sum[ROW][COL])
{
    int i, j;
    for(i=0; i<ROW; i++)
    {
        for(j=0; j<COL; j++)
        {
            sum[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void multiply_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int product[ROW][COL])
{
    int i, j, k;
    for(i=0; i<ROW; i++)
    {
        for(j=0; j<COL; j++)
        {
            product[i][j] = 0;
            for(k=0; k<ROW; k++)
            {
                product[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main()
{
    srand(time(NULL)); // initialize random number generator with current time
    int matrix1[ROW][COL], matrix2[ROW][COL], sum[ROW][COL], product[ROW][COL];
    create_matrix(matrix1);
    create_matrix(matrix2);
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("Matrix 2:\n");
    print_matrix(matrix2);
    add_matrices(matrix1, matrix2, sum);
    printf("Sum of matrices:\n");
    print_matrix(sum);
    multiply_matrices(matrix1, matrix2, product);
    printf("Product of matrices:\n");
    print_matrix(product);
    return 0;
}