//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

typedef struct matrixNode {
    int **data;
    int rows, cols;
    struct matrixNode *next;
} matrixNode;

void printMatrix(int **matrix, int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

matrixNode *createMatrixNode(int rows, int cols) {
    matrixNode *newNode = (matrixNode *)malloc(sizeof(matrixNode));
    newNode->rows = rows;
    newNode->cols = cols;

    newNode->data = (int **)calloc(rows, sizeof(int *));
    for (int i = 0; i < rows; i++) {
        newNode->data[i] = (int *)calloc(cols, sizeof(int));
    }

    newNode->next = NULL;
    return newNode;
}

void addMatrices(matrixNode *matrix1, matrixNode *matrix2, matrixNode **sum) {
    int rows1 = matrix1->rows, cols1 = matrix1->cols, rows2 = matrix2->rows, cols2 = matrix2->cols;

    if (rows1 != rows2 || cols1 != cols2) {
        printf("Matrices can't be added as they have different dimensions.\n");
        return;
    }

    *sum = createMatrixNode(rows1, cols1);

    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols1; j++) {
            (*sum)->data[i][j] = matrix1->data[i][j] + matrix2->data[i][j];
        }
    }
}

void multiplyMatrices(matrixNode *matrix1, matrixNode *matrix2, matrixNode **product) {
    int rows1 = matrix1->rows, cols1 = matrix1->cols, rows2 = matrix2->rows, cols2 = matrix2->cols;

    if (cols1 != rows2) {
        printf("Matrices can't be multiplied as their dimensions don't match.\n");
        return;
    }

    *product = createMatrixNode(rows1, cols2);

    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            int sum = 0;
            for (int k = 0; k < cols1; k++) {
                sum += matrix1->data[i][k] * matrix2->data[k][j];
            }
            (*product)->data[i][j] = sum;
        }
    }
}

int main() {
    int m1Rows = 3, m1Cols = 3, m2Rows = 3, m2Cols = 3;

    matrixNode *matrix1 = createMatrixNode(m1Rows, m1Cols);
    matrixNode *matrix2 = createMatrixNode(m2Rows, m2Cols);
    matrixNode *sum = NULL, *product = NULL;

    printf("Enter elements for Matrix 1:\n");
    for (int i = 0; i < m1Rows; i++) {
        for (int j = 0; j < m1Cols; j++) {
            scanf("%d", &matrix1->data[i][j]);
        }
    }

    printf("Enter elements for Matrix 2:\n");
    for (int i = 0; i < m2Rows; i++) {
        for (int j = 0; j < m2Cols; j++) {
            scanf("%d", &matrix2->data[i][j]);
        }
    }

    addMatrices(matrix1, matrix2, &sum);
    printf("Sum:\n");
    printMatrix(sum->data, sum->rows, sum->cols);

    multiplyMatrices(matrix1, matrix2, &product);
    printf("Product:\n");
    printMatrix(product->data, product->rows, product->cols);

    freeMatrix(matrix1);
    freeMatrix(matrix2);
    freeMatrix(sum);
    freeMatrix(product);

    return 0;
}

void freeMatrix(matrixNode *matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        free(matrix->data[i]);
    }
    free(matrix->data);
    free(matrix);
}