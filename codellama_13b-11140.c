//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: Donald Knuth
void main() {
    int i, j, k;
    int matrix1[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int matrix2[3][3] = {
        {10, 11, 12},
        {13, 14, 15},
        {16, 17, 18}
    };
    int matrix3[3][3];
    // Matrix addition
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            matrix3[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
    // Matrix multiplication
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            matrix3[i][j] = 0;
            for (k = 0; k < 3; k++) {
                matrix3[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    // Matrix transpose
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            matrix3[j][i] = matrix1[i][j];
        }
    }
    // Matrix determinant
    int determinant = 0;
    for (i = 0; i < 3; i++) {
        determinant += matrix1[i][i] * matrix2[i][i];
    }
    // Matrix inverse
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            matrix3[i][j] = matrix1[i][j] / determinant;
        }
    }
    // Print the matrices
    printf("Matrix 1:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }
    printf("Matrix 2:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }
    printf("Matrix 3:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", matrix3[i][j]);
        }
        printf("\n");
    }
}