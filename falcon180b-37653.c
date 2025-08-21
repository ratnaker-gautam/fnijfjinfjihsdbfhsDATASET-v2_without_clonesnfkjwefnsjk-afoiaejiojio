//Falcon-180B DATASET v1.0 Category: Sorting ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10

typedef struct {
    int data;
    int row;
    int col;
} Element;

void generate_matrix(Element matrix[SIZE][SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            matrix[i][j].data = rand() % 100;
            matrix[i][j].row = i;
            matrix[i][j].col = j;
        }
    }
}

void print_matrix(Element matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%3d ", matrix[i][j].data);
        }
        printf("\n");
    }
}

void swap_elements(Element matrix[SIZE][SIZE], int row1, int col1, int row2, int col2) {
    Element temp = matrix[row1][col1];
    matrix[row1][col1] = matrix[row2][col2];
    matrix[row2][col2] = temp;
}

void sort_matrix_by_row(Element matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = i + 1; j < SIZE; ++j) {
            if (matrix[i][0].data > matrix[j][0].data) {
                swap_elements(matrix, i, 0, j, 0);
            }
        }
    }
}

void sort_matrix_by_col(Element matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = i + 1; j < SIZE; ++j) {
            if (matrix[0][i].data > matrix[0][j].data) {
                swap_elements(matrix, 0, i, 0, j);
            }
        }
    }
}

int main() {
    Element matrix[SIZE][SIZE];
    generate_matrix(matrix);
    printf("Before sorting:\n");
    print_matrix(matrix);
    sort_matrix_by_row(matrix);
    printf("\nAfter sorting by row:\n");
    print_matrix(matrix);
    sort_matrix_by_col(matrix);
    printf("\nAfter sorting by column:\n");
    print_matrix(matrix);
    return 0;
}