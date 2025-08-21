//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 60

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void init_board() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, k, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if ((i + k >= 0) && (i + k < ROWS)) {
                    count += board[(i + k)][j];
                }
            }
            for (k = -1; k <= 1; k++) {
                if ((j + k >= 0) && (j + k < COLS)) {
                    count += board[i][(j + k)];
                }
            }
            if (board[i][j] == 1) {
                if (count < 2) {
                    next_board[i][j] = 0;
                } else if (count > 3) {
                    next_board[i][j] = 0;
                } else {
                    next_board[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("Generation: %d\n", generation);
        next_generation();
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j] = next_board[i][j];
            }
        }
        generation++;
    }
    return 0;
}