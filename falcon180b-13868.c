//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE_CELL 1
#define DEAD_CELL 0

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            board[i][j] = DEAD_CELL;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; ++i) {
        for (j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0)
                continue;
            if (board[(row + i + ROWS) % ROWS][(col + j + COLS) % COLS] == ALIVE_CELL)
                ++count;
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == ALIVE_CELL && (neighbors < 2 || neighbors > 3))
                next_board[i][j] = DEAD_CELL;
            else if (board[i][j] == DEAD_CELL && neighbors == 3)
                next_board[i][j] = ALIVE_CELL;
            else
                next_board[i][j] = board[i][j];
        }
    }
}

void copy_board(int board[ROWS][COLS], int next_board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init_board();
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            if (rand() % 2 == 0)
                board[i][j] = ALIVE_CELL;
        }
    }
    while (1) {
        print_board();
        next_generation();
        copy_board(board, next_board);
        usleep(100000);
    }
    return 0;
}