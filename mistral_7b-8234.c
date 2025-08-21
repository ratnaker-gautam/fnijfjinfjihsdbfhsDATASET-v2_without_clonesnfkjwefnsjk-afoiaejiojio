//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#define ROWS 5
#define COLS 5

typedef struct {
    float data[ROWS][COLS];
    char name[20];
} Matrix;

void readMatrix(Matrix *mat);
void printMatrix(Matrix mat);
Matrix addMatrices(Matrix mat1, Matrix mat2);
Matrix multiplyMatrices(Matrix mat1, Matrix mat2);

int main() {
    Matrix mat1, mat2, result1, result2;

    // Name the matrices
    strcpy(mat1.name, "Montague");
    strcpy(mat2.name, "Capulet");

    // Read matrices
    readMatrix(&mat1);
    readMatrix(&mat2);

    // Add matrices
    result1 = addMatrices(mat1, mat2);
    printf("\n%s + %s = \n", mat1.name, mat2.name);
    printMatrix(result1);

    // Multiply matrices
    result2 = multiplyMatrices(mat1, mat2);
    printf("\n%s * %s = \n", mat1.name, mat2.name);
    printMatrix(result2);

    return 0;
}

void readMatrix(Matrix *mat) {
    int i, j;

    printf("\nEnter elements for %s matrix:\n", mat->name);
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            scanf("%f", &mat->data[i][j]);
        }
    }
}

void printMatrix(Matrix mat) {
    int i, j;

    printf("\n%s:\n", mat.name);
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%.2f ", mat.data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(Matrix mat1, Matrix mat2) {
    int i, j;
    Matrix result;

    result.name[0] = '\0';

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result.data[i][j] = mat1.data[i][j] + mat2.data[i][j];
        }
    }

    return result;
}

Matrix multiplyMatrices(Matrix mat1, Matrix mat2) {
    int i, j, k;
    float sum;
    Matrix result;

    result.name[0] = '\0';

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            sum = 0;
            for (k = 0; k < COLS; k++) {
                sum += mat1.data[i][k] * mat2.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }

    return result;
}