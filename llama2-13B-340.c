//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Matrix operations with an invasive twist!

// Function to add two matrices
void add_matrices(float (*matrix1)[3], float (*matrix2)[3]) {
    for (int i = 0; i < 3; i++) {
        matrix1[i][0] += matrix2[i][0];
        matrix1[i][1] += matrix2[i][1];
        matrix1[i][2] += matrix2[i][2];
    }
}

// Function to multiply a matrix by a scalar
void scale_matrix(float (*matrix)[3], float scalar) {
    for (int i = 0; i < 3; i++) {
        matrix[i][0] *= scalar;
        matrix[i][1] *= scalar;
        matrix[i][2] *= scalar;
    }
}

// Function to transpose a matrix
void transpose_matrix(float (*matrix)[3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float temp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = temp;
        }
    }
}

int main() {
    float matrix1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    float matrix2[3][3] = {{10, 20, 30}, {40, 50, 60}, {70, 80, 90}};
    float matrix3[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

    // Add two matrices
    add_matrices(matrix1, matrix2);
    printf("Added matrices: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%f ", matrix1[i][j]);
        }
        printf("\n");
    }

    // Scale a matrix by a scalar
    scale_matrix(matrix3, 2);
    printf("Scaled matrix: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%f ", matrix3[i][j]);
        }
        printf("\n");
    }

    // Transpose a matrix
    transpose_matrix(matrix1);
    printf("Transposed matrix: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%f ", matrix1[i][j]);
        }
        printf("\n");
    }

    return 0;
}