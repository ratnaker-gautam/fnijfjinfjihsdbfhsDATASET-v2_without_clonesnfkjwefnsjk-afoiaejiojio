//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

// Function to initialize matrix with random numbers
void init_matrix(int mat[][COL]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            mat[i][j] = rand()%100;
        }
    }
}

// Function to display matrix
void display_matrix(int mat[][COL]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Function to transpose matrix
void transpose_matrix(int mat[][COL], int mat_transpose[][ROW]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            mat_transpose[j][i] = mat[i][j];
        }
    }
}

// Function to multiply matrices
void multiply_matrices(int mat1[][COL], int mat2[][ROW], int mat_result[][ROW]) {
    int i, j, k;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            mat_result[i][j] = 0;
            for(k=0; k<COL; k++) {
                mat_result[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

int main() {
    int mat1[ROW][COL], mat2[ROW][COL], mat_result[ROW][COL];
    srand(time(NULL));
    init_matrix(mat1);
    init_matrix(mat2);
    display_matrix(mat1);
    display_matrix(mat2);
    transpose_matrix(mat1, mat_result);
    display_matrix(mat_result);
    multiply_matrices(mat1, mat2, mat_result);
    display_matrix(mat_result);
    return 0;
}