//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROWS 10
#define COLS 10

void generate_matrix(int matrix[ROWS][COLS])
{
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int matrix[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    int matrix1[ROWS][COLS], matrix2[ROWS][COLS], result[ROWS][COLS];

    generate_matrix(matrix1);
    generate_matrix(matrix2);

    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Matrix 2:\n");
    print_matrix(matrix2);

    int sum = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
            sum += result[i][j];
        }
    }

    printf("Sum of elements in the resultant matrix: %d\n", sum);

    printf("Resultant Matrix:\n");
    print_matrix(result);

    return 0;
}