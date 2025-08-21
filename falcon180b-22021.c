//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define GENERATIONS 100

enum {
    DEAD = 0,
    ALIVE = 1
};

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
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;
            if (i > 0 && board[i-1][j] == ALIVE) {
                alive_neighbors++;
            }
            if (i < ROWS-1 && board[i+1][j] == ALIVE) {
                alive_neighbors++;
            }
            if (j > 0 && board[i][j-1] == ALIVE) {
                alive_neighbors++;
            }
            if (j < COLS-1 && board[i][j+1] == ALIVE) {
                alive_neighbors++;
            }
            if (alive_neighbors == 3 || alive_neighbors == 2 && board[i][j] == ALIVE) {
                new_board[i][j] = ALIVE;
            } else {
                new_board[i][j] = DEAD;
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
    print_board(board);
    for (int i = 0; i < GENERATIONS; i++) {
        next_generation(board);
        print_board(board);
    }
    return 0;
}