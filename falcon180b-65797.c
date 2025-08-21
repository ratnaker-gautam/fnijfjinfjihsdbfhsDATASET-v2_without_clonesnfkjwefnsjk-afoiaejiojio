//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define ROWS 50
#define COLS 50
#define NEIGHBOR_CELLS 8
#define INITIAL_LIVE_CELLS 10

int board[ROWS][COLS];

void init_board() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }

    int count = 0;
    while (count < INITIAL_LIVE_CELLS) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (board[x][y] == 0) {
            board[x][y] = 1;
            count++;
        }
    }
}

void print_board() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, k, live_neighbors;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            live_neighbors = 0;

            for (k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < ROWS && board[i + k][j] == 1) {
                    live_neighbors++;
                }
            }

            for (k = -1; k <= 1; k++) {
                if (j + k >= 0 && j + k < COLS && board[i][j + k] == 1) {
                    live_neighbors++;
                }
            }

            if (live_neighbors == 2 || live_neighbors == 3) {
                board[i][j] = 1;
            } else if (live_neighbors > 3) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    int i;

    init_board();
    printf("Initial board:\n");
    print_board();

    for (i = 0; i < 10; i++) {
        next_generation();
        printf("Generation %d:\n", i + 1);
        print_board();
    }

    return 0;
}