//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

typedef struct Matrix
{
    int **arr;
    int rows;
    int cols;
} Matrix;

Matrix *createMatrix(int r, int c)
{
    Matrix *mat = (Matrix *)malloc(sizeof(Matrix));
    mat->rows = r;
    mat->cols = c;
    mat->arr = (int **)malloc(r * sizeof(int *) + c * sizeof(int));
    for (int i = 0; i < mat->rows; i++)
    {
        mat->arr[i] = (int *)malloc(c * sizeof(int));
    }
    return mat;
}

void printMatrix(Matrix *mat)
{
    for (int i = 0; i < mat->rows; i++)
    {
        for (int j = 0; j < mat->cols; j++)
        {
            printf("%d ", mat->arr[i][j]);
        }
        printf("\n");
    }
}

void addMatrix(Matrix *a, Matrix *b)
{
    if (a->rows != b->rows || a->cols != b->cols)
    {
        printf("Matrices must have the same dimensions.");
        return;
    }
    Matrix *c = createMatrix(a->rows, a->cols);
    for (int i = 0; i < a->rows; i++)
    {
        for (int j = 0; j < a->cols; j++)
        {
            c->arr[i][j] = a->arr[i][j] + b->arr[i][j];
        }
    }
    printMatrix(c);
    freeMatrix(c);
}

void freeMatrix(Matrix *mat)
{
    for (int i = 0; i < mat->rows; i++)
    {
        free(mat->arr[i]);
    }
    free(mat->arr);
    free(mat);
}

int main()
{
    Matrix *a = createMatrix(2, 3);
    a->arr[0][0] = 1;
    a->arr[0][1] = 2;
    a->arr[0][2] = 3;
    a->arr[1][0] = 4;
    a->arr[1][1] = 5;
    a->arr[1][2] = 6;

    Matrix *b = createMatrix(2, 3);
    b->arr[0][0] = 7;
    b->arr[0][1] = 8;
    b->arr[0][2] = 9;
    b->arr[1][0] = 10;
    b->arr[1][1] = 11;
    b->arr[1][2] = 12;

    addMatrix(a, b);

    freeMatrix(a);
    freeMatrix(b);

    return 0;
}