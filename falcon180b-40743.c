//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int board[ROWS][COLS] = {0};

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[ROWS][COLS] = {0};
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;
            if (board[i][j] == 1) {
                if (i > 0 && board[i-1][j] == 1) {
                    alive_neighbors++;
                }
                if (i < ROWS-1 && board[i+1][j] == 1) {
                    alive_neighbors++;
                }
                if (j > 0 && board[i][j-1] == 1) {
                    alive_neighbors++;
                }
                if (j < COLS-1 && board[i][j+1] == 1) {
                    alive_neighbors++;
                }
            }
            new_board[i][j] = (alive_neighbors == 3 || alive_neighbors == 2 && board[i][j] == 1)? 1 : 0;
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init_board();
    int iterations = 0;
    while (iterations < 100) {
        printf("Iteration %d:\n", iterations+1);
        print_board();
        next_generation();
        iterations++;
    }
    return 0;
}