//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 5
#define COLS 5
#define MAX_VALUE 100
#define MIN_VALUE 1

void generate_matrix(int matrix[ROWS][COLS]){
    int i,j;
    srand(time(NULL));
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            matrix[i][j] = rand()%(MAX_VALUE-MIN_VALUE+1)+MIN_VALUE;
        }
    }
}

void print_matrix(int matrix[ROWS][COLS]){
    int i,j;
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            printf("%d ",matrix[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int matrix1[ROWS][COLS],int matrix2[ROWS][COLS],int result[ROWS][COLS]){
    int i,j,k;
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            result[i][j] = 0;
            for(k=0;k<ROWS;k++){
                result[i][j] += matrix1[i][k]*matrix2[k][j];
            }
        }
    }
}

int main(){
    int matrix1[ROWS][COLS],matrix2[ROWS][COLS],result[ROWS][COLS];
    printf("Enter elements for matrix 1:\n");
    generate_matrix(matrix1);
    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Enter elements for matrix 2:\n");
    generate_matrix(matrix2);
    printf("Matrix 2:\n");
    print_matrix(matrix2);

    printf("Multiplication of matrices:\n");
    multiply_matrices(matrix1,matrix2,result);
    print_matrix(result);

    return 0;
}