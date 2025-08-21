//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void init_board();
void print_board();
void next_generation();

int board[ROWS][COLS];

int main() {
    srand(time(NULL));
    init_board();
    while (1) {
        print_board();
        next_generation();
        getchar();
    }
    return 0;
}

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
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count;
    int new_board[ROWS][COLS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0 && board[i-1][j] == 1) count++;
            if (i < ROWS-1 && board[i+1][j] == 1) count++;
            if (j > 0 && board[i][j-1] == 1) count++;
            if (j < COLS-1 && board[i][j+1] == 1) count++;
            if (count == 3 || count == 2 && board[i][j] == 1) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}