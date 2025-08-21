//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

int main() {
    //initialize random seed
    srand(time(NULL));

    //initialize matrices
    int matrix1[MAX][MAX], matrix2[MAX][MAX], result[MAX][MAX];

    //populate matrices with random numbers
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            matrix1[i][j] = rand() % 100;
            matrix2[i][j] = rand() % 100;
        }
    }

    //display matrices
    printf("Matrix 1:\n");
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix 2:\n");
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }

    //matrix addition
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }

    //display result
    printf("\nResult of matrix addition:\n");
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    //matrix subtraction
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }

    //display result
    printf("\nResult of matrix subtraction:\n");
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    //matrix multiplication
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            result[i][j] = 0;
            for(int k=0; k<MAX; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }

    //display result
    printf("\nResult of matrix multiplication:\n");
    for(int i=0; i<MAX; i++) {
        for(int j=0; j<MAX; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}