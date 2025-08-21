//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: lively
/* This program demonstrates various matrix operations using functions */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

/* Function to initialize matrix with random values */
void init_matrix(int mat[ROWS][COLS])
{
    int i, j;
    srand(time(NULL)); // Seed the random number generator
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            mat[i][j] = rand() % 10; // Generate random numbers between 0 and 9
        }
    }
}

/* Function to display a matrix */
void display_matrix(int mat[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

/* Function to add two matrices */
void add_matrices(int mat1[ROWS][COLS], int mat2[ROWS][COLS], int res[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            res[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

/* Function to subtract two matrices */
void subtract_matrices(int mat1[ROWS][COLS], int mat2[ROWS][COLS], int res[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            res[i][j] = mat1[i][j] - mat2[i][j];
        }
    }
}

/* Function to multiply two matrices */
void multiply_matrices(int mat1[ROWS][COLS], int mat2[ROWS][COLS], int res[ROWS][COLS])
{
    int i, j, k;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            res[i][j] = 0;
            for (k = 0; k < COLS; k++) {
                res[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

int main()
{
    int mat1[ROWS][COLS], mat2[ROWS][COLS], res[ROWS][COLS];

    /* Initialize matrices with random values */
    init_matrix(mat1);
    init_matrix(mat2);

    /* Display matrices */
    printf("Matrix 1:\n");
    display_matrix(mat1);
    printf("\nMatrix 2:\n");
    display_matrix(mat2);

    /* Perform matrix addition */
    add_matrices(mat1, mat2, res);
    printf("\nResult of matrix addition:\n");
    display_matrix(res);

    /* Perform matrix subtraction */
    subtract_matrices(mat1, mat2, res);
    printf("\nResult of matrix subtraction:\n");
    display_matrix(res);

    /* Perform matrix multiplication */
    multiply_matrices(mat1, mat2, res);
    printf("\nResult of matrix multiplication:\n");
    display_matrix(res);

    return 0;
}