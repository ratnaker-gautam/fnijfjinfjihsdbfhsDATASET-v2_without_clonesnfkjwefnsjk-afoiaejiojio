//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 100
#define BOARD_SIZE (ROWS * COLS)
#define POPULATION_SIZE 1000

void init_board(int board[BOARD_SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i * COLS + j] = rand() % 2;
        }
    }
}

void print_board(int board[BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i * COLS + j]);
        }
        printf("\n");
    }
}

void next_generation(int board[BOARD_SIZE]) {
    int new_board[BOARD_SIZE];
    int i, j, k, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                int x = i + k;
                int y = j + k;
                if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
                    count += board[(x * COLS + y)];
                }
            }
            if (board[i * COLS + j] == 1 && count < 2) {
                new_board[i * COLS + j] = 0;
            } else if (board[i * COLS + j] == 0 && count == 3) {
                new_board[i * COLS + j] = 1;
            } else {
                new_board[i * COLS + j] = board[i * COLS + j];
            }
        }
    }
    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    int board[BOARD_SIZE];
    int i;
    init_board(board);
    for (i = 0; i < POPULATION_SIZE; i++) {
        print_board(board);
        next_generation(board);
    }
    return 0;
}