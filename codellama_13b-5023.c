//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: romantic
/*
 * A romantic Sudoku solver example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SUDOKU_SIZE 9
#define SUDOKU_CELLS (SUDOKU_SIZE * SUDOKU_SIZE)

int sudoku[SUDOKU_SIZE][SUDOKU_SIZE] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void print_sudoku(int sudoku[SUDOKU_SIZE][SUDOKU_SIZE]) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            printf("%d ", sudoku[i][j]);
            if (j == 2 || j == 5) {
                printf("| ");
            }
        }
        printf("\n");
        if (i == 2 || i == 5) {
            printf("-------+-------+-------");
            printf("\n");
        }
    }
}

int check_cell(int sudoku[SUDOKU_SIZE][SUDOKU_SIZE], int row, int col) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        if (sudoku[row][i] == sudoku[row][col]) {
            return 0;
        }
    }

    for (int i = 0; i < SUDOKU_SIZE; i++) {
        if (sudoku[i][col] == sudoku[row][col]) {
            return 0;
        }
    }

    return 1;
}

int solve_sudoku(int sudoku[SUDOKU_SIZE][SUDOKU_SIZE]) {
    int row = 0;
    int col = 0;

    while (row < SUDOKU_SIZE && col < SUDOKU_SIZE) {
        if (sudoku[row][col] == 0) {
            for (int num = 1; num <= SUDOKU_SIZE; num++) {
                if (check_cell(sudoku, row, col)) {
                    sudoku[row][col] = num;

                    if (solve_sudoku(sudoku)) {
                        return 1;
                    } else {
                        sudoku[row][col] = 0;
                    }
                }
            }
            return 0;
        } else {
            col++;
            if (col == SUDOKU_SIZE) {
                col = 0;
                row++;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < SUDOKU_CELLS; i++) {
        sudoku[i / SUDOKU_SIZE][i % SUDOKU_SIZE] = rand() % SUDOKU_SIZE + 1;
    }

    print_sudoku(sudoku);

    if (solve_sudoku(sudoku)) {
        printf("Solved!\n");
        print_sudoku(sudoku);
    } else {
        printf("Unsolvable!\n");
    }

    return 0;
}