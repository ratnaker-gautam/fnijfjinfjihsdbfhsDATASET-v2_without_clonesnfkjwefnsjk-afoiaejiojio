//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: imaginative
#include <stdio.h>

#define ROWS 3
#define COLS 3

void print_matrix(int mat[ROWS][COLS]) {
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            printf("%d ",mat[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int mat1[ROWS][COLS] = {{1,2,3},{4,5,6},{7,8,9}};
    int mat2[ROWS][COLS] = {{9,8,7},{6,5,4},{3,2,1}};
    int sum[ROWS][COLS];
    int diff[ROWS][COLS];
    int prod[ROWS][COLS];
    int trans[ROWS][COLS];

    //Matrix Addition
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            sum[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
    printf("\nSum of Two Matrices:\n");
    print_matrix(sum);

    //Matrix Subtraction
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            diff[i][j] = mat1[i][j] - mat2[i][j];
        }
    }
    printf("\nDifference of Two Matrices:\n");
    print_matrix(diff);

    //Matrix Multiplication
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            prod[i][j] = 0;
            for(int k=0;k<ROWS;k++) {
                prod[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
    printf("\nProduct of Two Matrices:\n");
    print_matrix(prod);

    //Transpose of a Matrix
    for(int i=0;i<ROWS;i++) {
        for(int j=0;j<COLS;j++) {
            trans[i][j] = mat1[j][i];
        }
    }
    printf("\nTranspose of a Matrix:\n");
    print_matrix(trans);

    return 0;
}