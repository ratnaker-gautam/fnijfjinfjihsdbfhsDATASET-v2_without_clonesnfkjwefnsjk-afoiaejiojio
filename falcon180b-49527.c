//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: decentralized
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#define ROW 4
#define COLUMN 4

typedef struct{
    int row;
    int column;
    float value;
} Matrix;

Matrix create_matrix(int row, int column){
    Matrix matrix;
    matrix.row = row;
    matrix.column = column;
    matrix.value = (float)rand()/RAND_MAX;
    return matrix;
}

void print_matrix(Matrix matrix, int row, int column){
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            printf("%.2f ",matrix.value);
        }
        printf("\n");
    }
}

void add_matrix(Matrix matrix1, Matrix matrix2, int row, int column){
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            matrix1.value += matrix2.value;
        }
    }
}

void subtract_matrix(Matrix matrix1, Matrix matrix2, int row, int column){
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            matrix1.value -= matrix2.value;
        }
    }
}

void multiply_matrix(Matrix matrix1, Matrix matrix2, int row, int column){
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            for(int k=0;k<column;k++){
                matrix1.value += matrix2.value*matrix1.value;
            }
        }
    }
}

int main(){
    srand(time(NULL));
    Matrix matrix1 = create_matrix(ROW,COLUMN);
    Matrix matrix2 = create_matrix(ROW,COLUMN);
    printf("Matrix 1:\n");
    print_matrix(matrix1,ROW,COLUMN);
    printf("Matrix 2:\n");
    print_matrix(matrix2,ROW,COLUMN);
    add_matrix(matrix1,matrix2,ROW,COLUMN);
    printf("Addition of matrices:\n");
    print_matrix(matrix1,ROW,COLUMN);
    subtract_matrix(matrix1,matrix2,ROW,COLUMN);
    printf("Subtraction of matrices:\n");
    print_matrix(matrix1,ROW,COLUMN);
    multiply_matrix(matrix1,matrix2,ROW,COLUMN);
    printf("Multiplication of matrices:\n");
    print_matrix(matrix1,ROW,COLUMN);
    return 0;
}