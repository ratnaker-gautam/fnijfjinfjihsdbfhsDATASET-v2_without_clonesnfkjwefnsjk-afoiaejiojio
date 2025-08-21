//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_matrix(int matrix[][10], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int matrix1[][10], int matrix2[][10], int rows1, int cols1, int rows2, int cols2, int result[][10]) {
    for (int i = 0; i < rows2; i++) {
        for (int j = 0; j < cols1; j++) {
            for (int k = 0; k < cols2; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    int matrix1[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
                            {11, 12, 13, 14, 15, 16, 17, 18, 19, 20},
                            {21, 22, 23, 24, 25, 26, 27, 28, 29, 30},
                            {31, 32, 33, 34, 35, 36, 37, 38, 39, 40},
                            {41, 42, 43, 44, 45, 46, 47, 48, 49, 50},
                            {51, 52, 53, 54, 55, 56, 57, 58, 59, 60},
                            {61, 62, 63, 64, 65, 66, 67, 68, 69, 70},
                            {71, 72, 73, 74, 75, 76, 77, 78, 79, 80},
                            {81, 82, 83, 84, 85, 86, 87, 88, 89, 90},
                            {91, 92, 93, 94, 95, 96, 97, 98, 99, 100}};
    int matrix2[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
                            {11, 12, 13, 14, 15, 16, 17, 18, 19, 20},
                            {21, 22, 23, 24, 25, 26, 27, 28, 29, 30},
                            {31, 32, 33, 34, 35, 36, 37, 38, 39, 40},
                            {41, 42, 43, 44, 45, 46, 47, 48, 49, 50},
                            {51, 52, 53, 54, 55, 56, 57, 58, 59, 60},
                            {61, 62, 63, 64, 65, 66, 67, 68, 69, 70},
                            {71, 72, 73, 74, 75, 76, 77, 78, 79, 80},
                            {81, 82, 83, 84, 85, 86, 87, 88, 89, 90},
                            {91, 92, 93, 94, 95, 96, 97, 98, 99, 100}};
    int result[10][10];

    srand(time(NULL));
    for (int i = 0; i < 10000; i++) {
        int random_row = rand() % 10;
        int random_col = rand() % 10;
        matrix1[random_row][random_col] = rand() % 100;
        matrix2[random_row][random_col] = rand() % 100;
    }

    clock_t start_time = clock();
    multiply_matrices(matrix1, matrix2, 10, 10, 10, 10, result);
    clock_t end_time = clock();

    double execution_time = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", execution_time);

    print_matrix(result, 10, 10);

    return 0;
}