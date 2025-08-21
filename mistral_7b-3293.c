//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

typedef struct {
    float data[ROWS][COLS];
} Matrix;

Matrix createMatrix(void) {
    Matrix matrix;
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix.data[i][j] = (float) rand() / RAND_MAX;
        }
    }

    return matrix;
}

void displayMatrix(const Matrix *matrix) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%.2f ", matrix->data[i][j]);
        }
        printf("\n");
    }

    printf("\n");
}

Matrix addMatrices(const Matrix *a, const Matrix *b) {
    Matrix result;
    int i, j;

    result = createMatrix();

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result.data[i][j] = a->data[i][j] + b->data[i][j];
        }
    }

    return result;
}

int main() {
    Matrix a, b, sum;

    srand(time(NULL));

    a = createMatrix();
    displayMatrix(&a);

    b = createMatrix();
    displayMatrix(&b);

    sum = addMatrices(&a, &b);
    printf("Sum:\n");
    displayMatrix(&sum);

    return 0;
}