//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int board[ROWS][COLS];

void init_board() {
    int i, j;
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
            if (board[i][j]) {
                printf("*");
            } else {
                printf(" ");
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
            if (i > 0 && board[i - 1][j]) {
                count++;
            }
            if (i < ROWS - 1 && board[i + 1][j]) {
                count++;
            }
            if (j > 0 && board[i][j - 1]) {
                count++;
            }
            if (j < COLS - 1 && board[i][j + 1]) {
                count++;
            }
            if (board[i][j]) {
                if (count == 2 || count == 3) {
                    board[i][j] = 1;
                } else {
                    board[i][j] = 0;
                }
            } else {
                if (count == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        system("clear");
        printf("Generation %d\n", generation);
        print_board();
        next_generation();
        generation++;
        usleep(100000);
    }
    return 0;
}