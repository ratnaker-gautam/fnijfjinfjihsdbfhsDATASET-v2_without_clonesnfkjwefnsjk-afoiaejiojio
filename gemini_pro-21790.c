//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Let's create a couple of matrices to play with.
    int matrix_a[][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int matrix_b[][3] = {
        {10, 11, 12},
        {13, 14, 15},
        {16, 17, 18}
    };

    // How about we print them out to see what we're working with?
    printf("Matrix A:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix_a[i][j]);
        }
        printf("\n");
    }
    printf("Matrix B:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix_b[i][j]);
        }
        printf("\n");
    }

    // Now, let's add these matrices together! It's gonna be a wild ride.
    int matrix_c[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            matrix_c[i][j] = matrix_a[i][j] + matrix_b[i][j];
        }
    }

    // Drumroll, please! Here's our magnificent creation:
    printf("Matrix A + Matrix B:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix_c[i][j]);
        }
        printf("\n");
    }

    // But wait, there's more! What if we multiply our matrices?
    int matrix_d[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            matrix_d[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                matrix_d[i][j] += matrix_a[i][k] * matrix_b[k][j];
            }
        }
    }

    // Behold, the result of our multiplication magic:
    printf("Matrix A * Matrix B:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix_d[i][j]);
        }
        printf("\n");
    }

    // And so, our matrix adventure comes to an end. Farewell, my friends!
    return 0;
}