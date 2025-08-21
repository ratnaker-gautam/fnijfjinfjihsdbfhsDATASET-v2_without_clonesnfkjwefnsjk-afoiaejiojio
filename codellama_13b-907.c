//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: retro
// Retro-style Matrix Operations Program

#include <stdio.h>

int main() {
    int mat1[2][2] = {{1, 2}, {3, 4}};
    int mat2[2][2] = {{1, 2}, {3, 4}};
    int mat3[2][2];

    printf("Matrix 1: \n");
    print_matrix(mat1);
    printf("Matrix 2: \n");
    print_matrix(mat2);

    // Perform matrix operations
    add_matrices(mat1, mat2, mat3);
    printf("Matrix 1 + Matrix 2: \n");
    print_matrix(mat3);

    sub_matrices(mat1, mat2, mat3);
    printf("Matrix 1 - Matrix 2: \n");
    print_matrix(mat3);

    mul_matrices(mat1, mat2, mat3);
    printf("Matrix 1 x Matrix 2: \n");
    print_matrix(mat3);

    return 0;
}

void print_matrix(int mat[2][2]) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void add_matrices(int mat1[2][2], int mat2[2][2], int mat3[2][2]) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            mat3[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

void sub_matrices(int mat1[2][2], int mat2[2][2], int mat3[2][2]) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            mat3[i][j] = mat1[i][j] - mat2[i][j];
        }
    }
}

void mul_matrices(int mat1[2][2], int mat2[2][2], int mat3[2][2]) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            mat3[i][j] = mat1[i][j] * mat2[i][j];
        }
    }
}