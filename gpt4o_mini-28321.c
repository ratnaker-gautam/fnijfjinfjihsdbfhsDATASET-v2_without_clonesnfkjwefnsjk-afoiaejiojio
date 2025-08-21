//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int rows;
    int cols;
    double data[MAX_SIZE][MAX_SIZE];
} Matrix;

// Function prototypes
void initializeMatrix(Matrix* matrix, int rows, int cols);
void printMatrix(const Matrix* matrix);
Matrix addMatrices(const Matrix* A, const Matrix* B);
Matrix multiplyMatrices(const Matrix* A, const Matrix* B);
Matrix transposeMatrix(const Matrix* matrix);
int isSquareMatrix(const Matrix* matrix);
double determinant(const Matrix* matrix);
void freeMatrix(Matrix* matrix);

int main() {
    Matrix A, B, C;

    // Initialize matrices A and B
    initializeMatrix(&A, 3, 3);
    initializeMatrix(&B, 3, 3);

    // Fill matrices A and B with sample values
    A.data[0][0] = 1;  A.data[0][1] = 2;  A.data[0][2] = 3;
    A.data[1][0] = 0;  A.data[1][1] = 1;  A.data[1][2] = 4;
    A.data[2][0] = 5;  A.data[2][1] = 6;  A.data[2][2] = 0;

    B.data[0][0] = 7;  B.data[0][1] = 8;  B.data[0][2] = 9;
    B.data[1][0] = 1;  B.data[1][1] = 0;  B.data[1][2] = 3;
    B.data[2][0] = 2;  B.data[2][1] = 5;  B.data[2][2] = 2;

    // Print matrices A and B
    printf("Matrix A:\n");
    printMatrix(&A);
    printf("Matrix B:\n");
    printMatrix(&B);

    // Matrix addition
    C = addMatrices(&A, &B);
    printf("Result of A + B:\n");
    printMatrix(&C);
    
    // Matrix multiplication
    C = multiplyMatrices(&A, &B);
    printf("Result of A * B:\n");
    printMatrix(&C);

    // Transpose of matrix A
    C = transposeMatrix(&A);
    printf("Transpose of Matrix A:\n");
    printMatrix(&C);
    
    // Determinant of matrix A
    if (isSquareMatrix(&A)) {
        double det = determinant(&A);
        printf("Determinant of Matrix A: %.2f\n", det);
    } else {
        printf("Matrix A is not a square matrix, cannot compute determinant.\n");
    }

    return 0;
}

void initializeMatrix(Matrix* matrix, int rows, int cols) {
    if (rows > MAX_SIZE || cols > MAX_SIZE) {
        fprintf(stderr, "Error: Matrix size exceeds maximum allowable limits.\n");
        exit(EXIT_FAILURE);
    }
    matrix->rows = rows;
    matrix->cols = cols;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            matrix->data[i][j] = 0;
}

void printMatrix(const Matrix* matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            printf("%6.2f ", matrix->data[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

Matrix addMatrices(const Matrix* A, const Matrix* B) {
    Matrix result;
    initializeMatrix(&result, A->rows, A->cols);
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->cols; j++) {
            result.data[i][j] = A->data[i][j] + B->data[i][j];
        }
    }
    return result;
}

Matrix multiplyMatrices(const Matrix* A, const Matrix* B) {
    if (A->cols != B->rows) {
        fprintf(stderr, "Error: Incompatible matrix sizes for multiplication.\n");
        exit(EXIT_FAILURE);
    }
    Matrix result;
    initializeMatrix(&result, A->rows, B->cols);
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->cols; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < A->cols; k++) {
                result.data[i][j] += A->data[i][k] * B->data[k][j];
            }
        }
    }
    return result;
}

Matrix transposeMatrix(const Matrix* matrix) {
    Matrix transposed;
    initializeMatrix(&transposed, matrix->cols, matrix->rows);
    for (int i = 0; i < matrix->rows; i++)
        for (int j = 0; j < matrix->cols; j++)
            transposed.data[j][i] = matrix->data[i][j];
    return transposed;
}

int isSquareMatrix(const Matrix* matrix) {
    return matrix->rows == matrix->cols;
}

double determinant(const Matrix* matrix) {
    if (matrix->rows == 1) {
        return matrix->data[0][0];
    }
    if (matrix->rows == 2) {
        return (matrix->data[0][0] * matrix->data[1][1]) - 
               (matrix->data[0][1] * matrix->data[1][0]);
    }
    double det = 0;
    for (int x = 0; x < matrix->rows; x++) {
        Matrix subMatrix;
        int subi = 0;
        for (int i = 1; i < matrix->rows; i++) {
            int subj = 0;
            for (int j = 0; j < matrix->cols; j++) {
                if (j == x) continue;
                subMatrix.data[subi][subj] = matrix->data[i][j];
                subj++;
            }
            subi++;
        }
        det += (x % 2 == 0 ? matrix->data[0][x] : -matrix->data[0][x]) * determinant(&subMatrix);
    }
    return det;
}