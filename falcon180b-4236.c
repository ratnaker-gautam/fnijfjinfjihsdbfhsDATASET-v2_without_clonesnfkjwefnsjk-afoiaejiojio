//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];
int num_dropped = 0;
int num_connected = 0;
int top_row = -1;
int bottom_row = -1;
int left_col = -1;
int right_col = -1;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void drop_ball(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }

    if (board[row][col] == 0) {
        board[row][col] = 1;
        num_dropped++;

        if (top_row == -1) {
            top_row = row;
        }

        if (bottom_row == -1) {
            bottom_row = row;
        }

        if (left_col == -1) {
            left_col = col;
        }

        if (right_col == -1) {
            right_col = col;
        }
    }
}

void check_connectivity() {
    for (int i = top_row; i <= bottom_row; i++) {
        for (int j = left_col; j <= right_col; j++) {
            if (board[i][j] == 1) {
                num_connected++;
            }
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_board();

    for (int i = 0; i < 100; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        drop_ball(row, col);
    }

    print_board();

    printf("Number of balls dropped: %d\n", num_dropped);
    printf("Number of balls connected: %d\n", num_connected);

    return 0;
}