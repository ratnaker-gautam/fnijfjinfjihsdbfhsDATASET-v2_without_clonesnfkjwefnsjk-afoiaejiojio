//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DENSITY 0.5
#define TOTAL_STEPS 1000
#define STEP_DELAY 10 // in milliseconds

void init(int board[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            board[i][j] = rand() % 2 == 0? 0 : 1;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void percolate(int board[ROWS][COLS]) {
    int num_open_cells = 0;
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (board[i][j] == 1) {
                num_open_cells++;
            }
        }
    }
    if (num_open_cells == 0) {
        return;
    }
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (board[x][y] == 1) {
        board[x][y] = 0;
        percolate(board);
    } else {
        board[x][y] = 1;
        percolate(board);
    }
}

int main() {
    int board[ROWS][COLS];
    init(board);
    for (int i = 0; i < TOTAL_STEPS; ++i) {
        percolate(board);
        print_board(board);
        usleep(STEP_DELAY * 1000);
    }
    return 0;
}