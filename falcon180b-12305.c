//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];
int num_filled;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
    num_filled = 0;
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void add_water() {
    int i, j;
    srand(time(NULL));
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (board[x][y] == 1) {
        board[x][y] = -1;
        num_filled++;
    }
}

int main() {
    init_board();
    int i;
    for (i = 0; i < 100; i++) {
        add_water();
        print_board();
        printf("Number of filled cups: %d\n", num_filled);
        if (num_filled == ROWS * COLS - 1) {
            break;
        }
    }
    return 0;
}