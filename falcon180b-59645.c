//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define M 9

/* Function to print a matrix */
void print_matrix(int matrix[N][M])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

/* Function to check if a number is valid in a given row */
int is_valid_row(int matrix[N][M], int row, int num)
{
    int i;

    for (i = 0; i < M; i++) {
        if (matrix[row][i] == num) {
            return 0;
        }
    }

    return 1;
}

/* Function to check if a number is valid in a given column */
int is_valid_col(int matrix[N][M], int col, int num)
{
    int i;

    for (i = 0; i < N; i++) {
        if (matrix[i][col] == num) {
            return 0;
        }
    }

    return 1;
}

/* Function to check if a number is valid in a given 3x3 box */
int is_valid_box(int matrix[N][M], int row, int col, int num)
{
    int i, j;
    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (matrix[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

/* Function to solve a Sudoku puzzle using backtracking */
int solve_sudoku(int matrix[N][M])
{
    int row, col;
    int num;

    for (row = 0; row < N; row++) {
        for (col = 0; col < M; col++) {
            if (matrix[row][col] == 0) {
                for (num = 1; num <= 9; num++) {
                    if (is_valid_row(matrix, row, num) && is_valid_col(matrix, col, num) && is_valid_box(matrix, row, col, num)) {
                        matrix[row][col] = num;

                        if (solve_sudoku(matrix)) {
                            return 1;
                        }

                        matrix[row][col] = 0;
                    }
                }

                return 0;
            }
        }
    }

    return 1;
}

/* Function to generate a random Sudoku puzzle */
void generate_sudoku(int matrix[N][M])
{
    int row, col;

    srand(time(NULL));

    for (row = 0; row < N; row++) {
        for (col = 0; col < M; col++) {
            matrix[row][col] = rand() % 9 + 1;
        }
    }
}

/* Main function */
int main()
{
    int matrix[N][M];

    generate_sudoku(matrix);
    print_matrix(matrix);

    if (solve_sudoku(matrix)) {
        printf("Sudoku puzzle solved!\n");
    } else {
        printf("Sudoku puzzle not solved.\n");
    }

    return 0;
}