//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

int board[ROWS][COLS];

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
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                count++;
            }

            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                count++;
            }

            if (j > 0 && board[i][j - 1] == 1) {
                count++;
            }

            if (j < COLS - 1 && board[i][j + 1] == 1) {
                count++;
            }

            if (count == 3 || count == 2 && board[i][j] == 1) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    int i, j;

    init_board();

    printf("Initial board:\n");
    print_board();

    for (i = 0; i < 10; i++) {
        next_generation();
        printf("\nGeneration %d:\n", i + 1);
        print_board();
    }

    return 0;
}