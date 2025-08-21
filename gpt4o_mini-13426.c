//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int rows;
    int cols;
    int data[MAX_SIZE][MAX_SIZE];
} Matrix;

void initializeMatrix(Matrix* m, int rows, int cols) {
    m->rows = rows;
    m->cols = cols;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            m->data[r][c] = rand() % 10; // Random elements simulating scarce resources
        }
    }
}

void printMatrix(const Matrix* m) {
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            printf("%d ", m->data[r][c]);
        }
        printf("\n");
    }
}

Matrix addMatrices(const Matrix* m1, const Matrix* m2) {
    Matrix result;
    result.rows = m1->rows;
    result.cols = m1->cols;
    for (int r = 0; r < result.rows; r++) {
        for (int c = 0; c < result.cols; c++) {
            result.data[r][c] = m1->data[r][c] + m2->data[r][c]; // Gathering resources
        }
    }
    return result;
}

Matrix multiplyMatrices(const Matrix* m1, const Matrix* m2) {
    if (m1->cols != m2->rows) {
        fprintf(stderr, "Matrix multiplication not possible! \n");
        exit(EXIT_FAILURE);
    }
    Matrix result;
    result.rows = m1->rows;
    result.cols = m2->cols;
    for (int r = 0; r < result.rows; r++) {
        for (int c = 0; c < result.cols; c++) {
            result.data[r][c] = 0;
            for (int k = 0; k < m1->cols; k++) {
                result.data[r][c] += m1->data[r][k] * m2->data[k][c]; // Fusing resources
            }
        }
    }
    return result;
}

void freeResources(Matrix* m) {
    // No dynamic memory to free in this example, but placeholder for apocalypse
    printf("Resources freed from matrix.\n");
}

void simulation() {
    Matrix m1, m2, result;
    initializeMatrix(&m1, 3, 3);
    initializeMatrix(&m2, 3, 3);

    printf("Initial Resource Matrix 1:\n");
    printMatrix(&m1);
    printf("\nInitial Resource Matrix 2:\n");
    printMatrix(&m2);

    result = addMatrices(&m1, &m2);
    printf("\nCombined Resources (Addition):\n");
    printMatrix(&result);

    result = multiplyMatrices(&m1, &m2);
    printf("\nFused Resources (Multiplication):\n");
    printMatrix(&result);

    // Simulate freeing of resources
    freeResources(&m1);
    freeResources(&m2);
    freeResources(&result);
}

int main() {
    printf("=== Apocalyptic Resource Management Simulation ===\n");
    simulation();
    return 0;
}