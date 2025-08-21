//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9

void generate_puzzle(int puzzle[MAX_SIZE][MAX_SIZE]) {
    int i, j, k;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            puzzle[i][j] = 0;
        }
    }
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            puzzle[i][j] = rand() % MAX_SIZE + 1;
        }
    }
}

void print_puzzle(int puzzle[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

int is_row_valid(int puzzle[MAX_SIZE][MAX_SIZE], int row, int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (puzzle[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int is_col_valid(int puzzle[MAX_SIZE][MAX_SIZE], int col, int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (puzzle[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int is_box_valid(int puzzle[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (puzzle[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int solve_puzzle(int puzzle[MAX_SIZE][MAX_SIZE]) {
    int i, j, k;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (puzzle[i][j] == 0) {
                for (k = 1; k <= MAX_SIZE; k++) {
                    if (is_row_valid(puzzle, i, k) && is_col_valid(puzzle, j, k) && is_box_valid(puzzle, i, j, k)) {
                        puzzle[i][j] = k;
                        if (solve_puzzle(puzzle)) {
                            return 1;
                        } else {
                            puzzle[i][j] = 0;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int puzzle[MAX_SIZE][MAX_SIZE];
    int i, j;
    generate_puzzle(puzzle);
    print_puzzle(puzzle);
    if (solve_puzzle(puzzle)) {
        printf("Solution found!\n");
    } else {
        printf("No solution found.\n");
    }
    return 0;
}