//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: automated
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rows;
    int cols;
    int *data;
} matrix;

matrix createMatrix(int rows, int cols) {
    matrix m;
    m.rows = rows;
    m.cols = cols;
    m.data = (int *)malloc(rows * cols * sizeof(int));
    return m;
}

void printMatrix(matrix m) {
    int i, j;
    for (i = 0; i < m.rows; i++) {
        for (j = 0; j < m.cols; j++) {
            printf("%3d ", m.data[i * m.cols + j]);
        }
        printf("\n");
    }
}

matrix addMatrices(matrix a, matrix b) {
    matrix c;
    c.rows = a.rows;
    c.cols = a.cols;
    c.data = (int *)malloc(c.rows * c.cols * sizeof(int));

    int i, j;
    for (i = 0; i < c.rows; i++) {
        for (j = 0; j < c.cols; j++) {
            c.data[i * c.cols + j] = a.data[i * a.cols + j] + b.data[i * b.cols + j];
        }
    }
    return c;
}

int main() {
    int m = 3, n = 3, p = 3, q = 3;

    matrix a = createMatrix(m, n);
    matrix b = createMatrix(p, q);

    int i, j;

    for (i = 0; i < m * n; i++) {
        scanf("%d", &a.data[i]);
    }

    for (i = 0; i < p * q; i++) {
        scanf("%d", &b.data[i]);
    }

    if (m != p || n != q) {
        printf("Matrices can't be added.\n");
        return 1;
    }

    matrix c = addMatrices(a, b);

    printMatrix(a);
    printf("\n");
    printMatrix(b);
    printf("\n");
    printMatrix(c);

    free(a.data);
    free(b.data);
    free(c.data);

    return 0;
}