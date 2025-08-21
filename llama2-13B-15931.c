//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

// Function to multiply two matrices
void matrix_multiply(float (*a)[3], float (*b)[3], float (*c)[3]) {
    int i, j, k;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void matrix_transpose(float (*a)[3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            float temp = a[j][i];
            a[j][i] = a[i][j];
            a[i][j] = temp;
        }
    }
}

// Function to rotate a matrix by 90 degrees clockwise
void matrix_rotate(float (*a)[3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            float temp = a[i][j];
            a[i][j] = a[j][i];
            a[j][i] = temp;
        }
    }
}

int main() {
    float a[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    float b[3][3] = {{10, 20, 30}, {40, 50, 60}, {70, 80, 90}};
    float c[3][3];

    // Multiply two matrices
    matrix_multiply(a, b, c);
    printf("Matrix product: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%.2f ", c[i][j]);
        }
        printf("\n");
    }

    // Transpose a matrix
    matrix_transpose(a);
    printf("Transposed matrix: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%.2f ", a[i][j]);
        }
        printf("\n");
    }

    // Rotate a matrix by 90 degrees clockwise
    matrix_rotate(a);
    printf("Rotated matrix: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%.2f ", a[i][j]);
        }
        printf("\n");
    }

    return 0;
}