//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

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
            int alive_neighbours = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                alive_neighbours++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                alive_neighbours++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                alive_neighbours++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                alive_neighbours++;
            }

            if (board[i][j] == 1 && (alive_neighbours == 2 || alive_neighbours == 3)) {
                new_board[i][j] = 1;
            } else if (board[i][j] == 0 && alive_neighbours == 3) {
                new_board[i][j] = 1;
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

    while (1) {
        print_board(board);
        next_generation(board);
        printf("\n");
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}