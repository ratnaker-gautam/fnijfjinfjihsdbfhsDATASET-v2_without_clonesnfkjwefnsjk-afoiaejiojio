//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                printf(".");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void update_board() {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k >= 0 && i + k < ROWS) && (j + l >= 0 && j + l < COLS)) {
                        alive_neighbors += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j] == 1 && (alive_neighbors == 2 || alive_neighbors == 3)) {
                new_board[i][j] = 1;
            } else if (board[i][j] == 1 && alive_neighbors < 2) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && alive_neighbors == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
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
    init_board();
    while (1) {
        print_board();
        update_board();
    }
    return 0;
}