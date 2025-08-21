//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int rows;
    int cols;
    int **data;
} Matrix;

// Function prototypes
Matrix* create_matrix(int rows, int cols);
void delete_matrix(Matrix* matrix);
void print_matrix(Matrix* matrix);
Matrix* add_matrices(Matrix* a, Matrix* b);
Matrix* multiply_matrices(Matrix* a, Matrix* b);
void fill_matrix(Matrix* matrix);
int menu();

int main() {
    Matrix *matrixA = NULL, *matrixB = NULL, *resultMatrix = NULL;
    int choice;
    
    while (1) {
        choice = menu();

        switch (choice) {
            case 1: // Create matrix A
                int rowsA, colsA;
                printf("Enter the number of rows and columns for Matrix A: ");
                scanf("%d %d", &rowsA, &colsA);
                matrixA = create_matrix(rowsA, colsA);
                fill_matrix(matrixA);
                print_matrix(matrixA);
                break;
                
            case 2: // Create matrix B
                int rowsB, colsB;
                printf("Enter the number of rows and columns for Matrix B: ");
                scanf("%d %d", &rowsB, &colsB);
                matrixB = create_matrix(rowsB, colsB);
                fill_matrix(matrixB);
                print_matrix(matrixB);
                break;

            case 3: // Add matrices
                if (matrixA && matrixB && matrixA->rows == matrixB->rows && matrixA->cols == matrixB->cols) {
                    resultMatrix = add_matrices(matrixA, matrixB);
                    printf("Result of A + B:\n");
                    print_matrix(resultMatrix);
                } else {
                    printf("Matrices must be of the same dimensions to add.\n");
                }
                break;

            case 4: // Multiply matrices
                if (matrixA && matrixB && matrixA->cols == matrixB->rows) {
                    resultMatrix = multiply_matrices(matrixA, matrixB);
                    printf("Result of A * B:\n");
                    print_matrix(resultMatrix);
                } else {
                    printf("Invalid dimensions for multiplication.\n");
                }
                break;

            case 5: // Exit
                delete_matrix(matrixA);
                delete_matrix(matrixB);
                delete_matrix(resultMatrix);
                printf("Exiting the program.\n");
                return 0;

            default:
                printf("Please choose a valid option.\n");
        }
    }
}

// Functions Implementations
Matrix* create_matrix(int rows, int cols) {
    Matrix* matrix = (Matrix*)malloc(sizeof(Matrix));
    matrix->rows = rows;
    matrix->cols = cols;
    matrix->data = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix->data[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}

void delete_matrix(Matrix* matrix) {
    if (matrix) {
        for (int i = 0; i < matrix->rows; i++) {
            free(matrix->data[i]);
        }
        free(matrix->data);
        free(matrix);
    }
}

void print_matrix(Matrix* matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            printf("%d ", matrix->data[i][j]);
        }
        printf("\n");
    }
}

Matrix* add_matrices(Matrix* a, Matrix* b) {
    Matrix* result = create_matrix(a->rows, a->cols);
    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < a->cols; j++) {
            result->data[i][j] = a->data[i][j] + b->data[i][j];
        }
    }
    return result;
}

Matrix* multiply_matrices(Matrix* a, Matrix* b) {
    Matrix* result = create_matrix(a->rows, b->cols);
    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            result->data[i][j] = 0;
            for (int k = 0; k < a->cols; k++) {
                result->data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
    return result;
}

void fill_matrix(Matrix* matrix) {
    printf("Fill the matrix with values:\n");
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            printf("Enter element [%d][%d]: ", i, j);
            scanf("%d", &matrix->data[i][j]);
        }
    }
}

int menu() {
    int choice;
    printf("\nMatrix Operations Menu:\n");
    printf("1. Create Matrix A\n");
    printf("2. Create Matrix B\n");
    printf("3. Add Matrices\n");
    printf("4. Multiply Matrices\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}