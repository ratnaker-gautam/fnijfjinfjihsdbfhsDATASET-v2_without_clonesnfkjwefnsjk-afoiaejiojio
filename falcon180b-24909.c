//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define POPULATION_DENSITY 0.5

void init_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j]) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

void next_generation(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (neighbors == 3) {
                new_board[i][j] = 1;
            } else if (neighbors == 2) {
                new_board[i][j] = board[i][j];
            } else {
                new_board[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);
    int alive_cells = 0;

    while (1) {
        print_board(board);
        alive_cells = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j]) {
                    alive_cells++;
                }
            }
        }
        if (alive_cells == 0 || alive_cells == ROWS * COLS) {
            break;
        }
        next_generation(board);
    }

    return 0;
}