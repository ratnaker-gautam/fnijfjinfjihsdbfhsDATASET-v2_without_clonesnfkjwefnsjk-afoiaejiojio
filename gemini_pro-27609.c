//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: safe
#include <stdio.h>
#include <stdlib.h>

typedef struct matrix {
    int rows;
    int cols;
    int **data;
} Matrix;

Matrix *create_matrix(int rows, int cols) {
    Matrix *matrix = malloc(sizeof(Matrix));
    if (matrix == NULL) {
        return NULL;
    }
    matrix->rows = rows;
    matrix->cols = cols;
    matrix->data = malloc(sizeof(int *) * rows);
    if (matrix->data == NULL) {
        free(matrix);
        return NULL;
    }
    for (int i = 0; i < rows; i++) {
        matrix->data[i] = malloc(sizeof(int) * cols);
        if (matrix->data[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix->data[j]);
            }
            free(matrix->data);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

void free_matrix(Matrix *matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        free(matrix->data[i]);
    }
    free(matrix->data);
    free(matrix);
}

Matrix *add_matrices(Matrix *m1, Matrix *m2) {
    if (m1->rows != m2->rows || m1->cols != m2->cols) {
        return NULL;
    }
    Matrix *result = create_matrix(m1->rows, m1->cols);
    if (result == NULL) {
        return NULL;
    }
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m1->cols; j++) {
            result->data[i][j] = m1->data[i][j] + m2->data[i][j];
        }
    }
    return result;
}

Matrix *subtract_matrices(Matrix *m1, Matrix *m2) {
    if (m1->rows != m2->rows || m1->cols != m2->cols) {
        return NULL;
    }
    Matrix *result = create_matrix(m1->rows, m1->cols);
    if (result == NULL) {
        return NULL;
    }
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m1->cols; j++) {
            result->data[i][j] = m1->data[i][j] - m2->data[i][j];
        }
    }
    return result;
}

Matrix *multiply_matrices(Matrix *m1, Matrix *m2) {
    if (m1->cols != m2->rows) {
        return NULL;
    }
    Matrix *result = create_matrix(m1->rows, m2->cols);
    if (result == NULL) {
        return NULL;
    }
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m2->cols; j++) {
            result->data[i][j] = 0;
            for (int k = 0; k < m1->cols; k++) {
                result->data[i][j] += m1->data[i][k] * m2->data[k][j];
            }
        }
    }
    return result;
}

void print_matrix(Matrix *matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            printf("%d ", matrix->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Matrix *m1 = create_matrix(3, 3);
    if (m1 == NULL) {
        printf("Error: Could not create matrix.\n");
        return 1;
    }
    Matrix *m2 = create_matrix(3, 3);
    if (m2 == NULL) {
        printf("Error: Could not create matrix.\n");
        free_matrix(m1);
        return 1;
    }
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m1->cols; j++) {
            m1->data[i][j] = i + j;
            m2->data[i][j] = i - j;
        }
    }
    printf("Matrix 1:\n");
    print_matrix(m1);
    printf("\nMatrix 2:\n");
    print_matrix(m2);
    Matrix *result = add_matrices(m1, m2);
    if (result == NULL) {
        printf("Error: Could not add matrices.\n");
        free_matrix(m1);
        free_matrix(m2);
        return 1;
    }
    printf("\nResult of addition:\n");
    print_matrix(result);
    free_matrix(result);
    result = subtract_matrices(m1, m2);
    if (result == NULL) {
        printf("Error: Could not subtract matrices.\n");
        free_matrix(m1);
        free_matrix(m2);
        return 1;
    }
    printf("\nResult of subtraction:\n");
    print_matrix(result);
    free_matrix(result);
    result = multiply_matrices(m1, m2);
    if (result == NULL) {
        printf("Error: Could not multiply matrices.\n");
        free_matrix(m1);
        free_matrix(m2);
        return 1;
    }
    printf("\nResult of multiplication:\n");
    print_matrix(result);
    free_matrix(result);
    free_matrix(m1);
    free_matrix(m2);
    return 0;
}