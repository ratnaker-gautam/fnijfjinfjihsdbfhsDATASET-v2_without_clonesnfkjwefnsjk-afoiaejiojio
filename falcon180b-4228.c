//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 40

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
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, k, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k >= 0 && i + k < ROWS) && (j + l >= 0 && j + l < COLS)) {
                        count += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                next_board[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                next_board[i][j] = 1;
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

int main() {
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        next_generation();
        generation++;
        if (memcmp(board, next_board, sizeof(board)) == 0) {
            printf("Game over after %d generations\n", generation);
            break;
        }
        memcpy(board, next_board, sizeof(board));
    }
    return 0;
}