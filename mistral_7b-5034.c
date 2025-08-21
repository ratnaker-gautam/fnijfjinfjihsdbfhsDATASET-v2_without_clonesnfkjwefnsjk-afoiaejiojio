//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

typedef struct {
    int data[ROWS][COLS];
} Matrix;

void printMatrix(Matrix m) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            printf("%3d ", m.data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(Matrix a, Matrix b) {
    int i, j;
    Matrix c;

    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            c.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return c;
}

int main() {
    Matrix a, b, sum;
    int i, j;

    a.data[0][0] = 2; a.data[0][1] = 4; a.data[0][2] = 6;
    a.data[1][0] = 7; a.data[1][1] = 8; a.data[1][2] = 9;
    a.data[2][0] = 1; a.data[2][1] = 2; a.data[2][2] = 3;

    b.data[0][0] = 5; b.data[0][1] = 6; b.data[0][2] = 7;
    b.data[1][0] = 8; b.data[1][1] = 9; b.data[1][2] = 1;
    b.data[2][0] = 3; b.data[2][1] = 2; b.data[2][2] = 1;

    sum = addMatrices(a, b);

    printf("\nMatrix A:\n");
    printMatrix(a);
    printf("\nMatrix B:\n");
    printMatrix(b);
    printf("\nSum of Matrix A and Matrix B:\n");
    printMatrix(sum);

    return 0;
}