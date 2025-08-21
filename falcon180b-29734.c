//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 100
#define POPULATION_DENSITY 0.5

void init_board(int board[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbors(int board[ROWS][COLS], int x, int y, int count) {
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS) {
                count += board[ny][nx];
            }
        }
    }
}

void next_generation(int board[ROWS][COLS]) {
    int i, j;
    int new_board[ROWS][COLS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int count = 0;
            count_neighbors(board, i, j, count);
            if (board[i][j] == 1) {
                if (count < 2) {
                    new_board[i][j] = 0;
                } else if (count > 3) {
                    new_board[i][j] = 0;
                } else {
                    new_board[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    int board[ROWS][COLS];
    init_board(board);
    int i, j;
    for (i = 0; i < 100; i++) {
        print_board(board);
        next_generation(board);
    }
    return 0;
}