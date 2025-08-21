//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define N 2048
#define M 65537
#define PI 3.1415926535897932384626

void init_matrix(int matrix[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            matrix[i][j] = rand() % 2;
        }
    }
}

int mod(int a, int b)
{
    return ((a % b) + b) % b;
}

void print_matrix(int matrix[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    srand(time(NULL));
    int matrix1[N][N], matrix2[N][N], result[N][N];
    init_matrix(matrix1);
    init_matrix(matrix2);
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("Matrix 2:\n");
    print_matrix(matrix2);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            result[i][j] = 0;
        }
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            for (int k = 0; k < N; k++)
            {
                result[i][j] = (result[i][j] + mod(matrix1[i][k] * matrix2[k][j], M)) % M;
            }
        }
    }
    printf("Result:\n");
    print_matrix(result);
    return 0;
}