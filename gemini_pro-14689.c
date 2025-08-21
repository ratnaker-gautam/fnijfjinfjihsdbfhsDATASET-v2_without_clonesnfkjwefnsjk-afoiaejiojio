//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>
#define SUDOKU_SIZE 9

int grid[SUDOKU_SIZE][SUDOKU_SIZE];
int row_mask[SUDOKU_SIZE][1<<SUDOKU_SIZE];
int col_mask[SUDOKU_SIZE][1<<SUDOKU_SIZE];
int box_mask[SUDOKU_SIZE][1<<SUDOKU_SIZE];

void init_masks() {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int mask = 0; mask < (1<<SUDOKU_SIZE); mask++) {
            row_mask[i][mask] = col_mask[i][mask] = box_mask[i][mask] = (1<<SUDOKU_SIZE) - 1;
        }
    }
}

int get_box_index(int row, int col) {
    return (row / 3) * 3 + col / 3;
}

void update_masks(int row, int col, int val) {
    row_mask[row][val] &= ~(1<<col);
    col_mask[col][val] &= ~(1<<row);
    box_mask[get_box_index(row, col)][val] &= ~(1<<((row%3)*3 + col%3));
}

int find_empty_cell(int* row, int* col) {
    for (*row = 0; *row < SUDOKU_SIZE; (*row)++) {
        for (*col = 0; *col < SUDOKU_SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return 1;
            }
        }
    }
    return 0;
}

int is_valid_move(int row, int col, int val) {
    return row_mask[row][val] & col_mask[col][val] & box_mask[get_box_index(row, col)][val];
}

int solve_sudoku(int* solved) {
    int row, col;
    if (!find_empty_cell(&row, &col)) {
        *solved = 1;
        return 1;
    }
    for (int val = 1; val <= SUDOKU_SIZE; val++) {
        if (is_valid_move(row, col, val)) {
            grid[row][col] = val;
            update_masks(row, col, val);
            if (solve_sudoku(solved)) {
                return 1;
            }
            grid[row][col] = 0;
            update_masks(row, col, 0);
        }
    }
    return 0;
}

void print_sudoku() {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int solved = 0;
    init_masks();
    solve_sudoku(&solved);
    if (solved) {
        printf("Sudoku solved:\n");
        print_sudoku();
    } else {
        printf("Sudoku could not be solved.\n");
    }
    return 0;
}