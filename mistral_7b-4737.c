//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    float **matrix;
    size_t rows;
    size_t columns;
} Matrix;

Matrix create_matrix() {
    Matrix m = {NULL, 0, WIDTH};

    m.matrix = malloc(m.rows * sizeof(float *));

    if (m.matrix == NULL) {
        fprintf(stderr, "Memory error: failed to allocate %zu bytes for matrix rows.\n", m.rows * sizeof(float *));
        free(m.matrix);
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < m.rows; i++) {
        m.matrix[i] = malloc(m.columns * sizeof(float));

        if (m.matrix[i] == NULL) {
            fprintf(stderr, "Memory error: failed to allocate %zu bytes for row %zu.\n", m.columns * sizeof(float), i + 1);

            for (size_t j = 0; j < i; j++)
                free(m.matrix[j]);

            free(m.matrix);
            exit(EXIT_FAILURE);
        }
    }

    return m;
}

void print_matrix(const Matrix *m) {
    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->columns; j++) {
            printf("%g ", m->matrix[i][j]);
        }
        printf("\n");
    }
}

void destroy_matrix(Matrix *m) {
    if (m == NULL || m->matrix == NULL)
        return;

    for (size_t i = 0; i < m->rows; i++)
        free(m->matrix[i]);

    free(m->matrix);
    m->matrix = NULL;
}

int main() {
    Matrix A = create_matrix();

    for (size_t i = 0; i < A.rows; i++)
        for (size_t j = 0; j < A.columns; j++)
            A.matrix[i][j] = (i + 1) * (j + 1);

    print_matrix(&A);

    destroy_matrix(&A);

    return EXIT_SUCCESS;
}