//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int board[ROWS][COLS];
int num_filled;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
    num_filled = 0;
}

void display_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int is_valid(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        return 1;
    }
    return 0;
}

int count_neighbors(int row, int col) {
    int count = 0;
    if (is_valid(row - 1, col - 1) && board[row - 1][col - 1] == 1) {
        count++;
    }
    if (is_valid(row - 1, col)) {
        count++;
    }
    if (is_valid(row - 1, col + 1) && board[row - 1][col + 1] == 1) {
        count++;
    }
    if (is_valid(row, col - 1) && board[row][col - 1] == 1) {
        count++;
    }
    if (is_valid(row, col + 1) && board[row][col + 1] == 1) {
        count++;
    }
    if (is_valid(row + 1, col - 1) && board[row + 1][col - 1] == 1) {
        count++;
    }
    if (is_valid(row + 1, col)) {
        count++;
    }
    if (is_valid(row + 1, col + 1) && board[row + 1][col + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int row, col;
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (board[row][col] == 0) {
                int num_neighbors = count_neighbors(row, col);
                if (num_neighbors == 3) {
                    board[row][col] = 1;
                    num_filled++;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int filled_cells = 0;
    while (filled_cells < 500) {
        int row, col;
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == 0) {
            board[row][col] = 1;
            filled_cells++;
        }
    }
    display_board();
    percolate();
    display_board();
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}