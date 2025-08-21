//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int board[ROWS][COLS];
int drops = 0;
int connected_components = 0;

void init_board() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            board[i][j] = -1;
        }
    }
}

void draw_board() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int is_valid_move(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        return 1;
    }
    return 0;
}

void percolate(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (board[row][col] == -1) {
        return;
    }
    if (board[row][col] == 1) {
        connected_components++;
    }
    board[row][col] = 1;
    percolate(row - 1, col);
    percolate(row + 1, col);
    percolate(row, col - 1);
    percolate(row, col + 1);
}

int main() {
    srand(time(NULL));
    init_board();

    for (int i = 0; i < DROPS; ++i) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (is_valid_move(row, col) && board[row][col] == -1) {
            board[row][col] = 1;
            drops++;
        }
    }

    draw_board();

    percolate(0, 0);

    printf("\nConnected Components: %d\n", connected_components);

    return 0;
}