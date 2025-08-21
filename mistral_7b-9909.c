//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#define BOARD_SIZE 9
typedef struct {
    int value;
    bool is_used;
} cell;
cell board[BOARD_SIZE][BOARD_SIZE];
bool check_row(int row, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i].value == num && board[row][i].is_used) {
            return false;
        }
    }
    return true;
}
bool check_column(int column, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][column].value == num && board[i][column].is_used) {
            return false;
        }
    }
    return true;
}
bool check_box(int box_x, int box_y, int num) {
    int start_x = box_x * 3;
    int start_y = box_y * 3;
    for (int i = start_x; i < start_x + 3; i++) {
        for (int j = start_y; j < start_y + 3; j++) {
            if (board[i][j].value == num && board[i][j].is_used) {
                return false;
            }
        }
    }
    return true;
}
bool is_valid(int row, int column, int num) {
    return check_row(row, num) && check_column(column, num) && check_box(column / 3, row / 3, num);
}
bool solve_sudoku(int row, int column) {
    if (row == BOARD_SIZE) {
        return true;
    }
    if (column == BOARD_SIZE) {
        return solve_sudoku(row + 1, 0);
    }
    if (board[row][column].value != 0) {
        return solve_sudoku(row, column + 1);
    }
    for (int num = 1; num <= BOARD_SIZE; num++) {
        if (is_valid(row, column, num)) {
            board[row][column].value = num;
            if (solve_sudoku(row, column + 1)) {
                return true;
            }
            board[row][column].value = 0;
        }
    }
    return false;
}
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j].value);
        }
        printf("\n");
    }
}
int main() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].is_used = false;
            if (rand() % 2) {
                board[i][j].value = rand() % (BOARD_SIZE + 1);
                board[i][j].is_used = true;
            }
        }
    }
    if (solve_sudoku(0, 0)) {
        print_board();
    } else {
        printf("No solution exists.\n");
    }
    return 0;
}