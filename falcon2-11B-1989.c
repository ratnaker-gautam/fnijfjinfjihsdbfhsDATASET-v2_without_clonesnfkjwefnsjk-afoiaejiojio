//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: puzzling
#include <stdio.h>

#define MAX 10

int main() {
    // Define 2D matrix
    int matrix[MAX][MAX] = {{1, 2, 3},
                        {4, 5, 6},
                        {7, 8, 9}};

    // Print matrix
    printf("Initial Matrix:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Transpose matrix
    int transpose[MAX][MAX] = {0};
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }

    // Print transposed matrix
    printf("Transposed Matrix:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", transpose[i][j]);
        }
        printf("\n");
    }

    // Multiply matrix by scalar
    printf("Multiplied by 2:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] *= 2;
        }
    }

    // Print multiplied matrix
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}