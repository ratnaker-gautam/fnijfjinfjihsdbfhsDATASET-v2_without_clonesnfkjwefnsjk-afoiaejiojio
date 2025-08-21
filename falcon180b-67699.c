//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int board[ROWS][COLS];
int num_drops;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void drop() {
    int i = rand() % ROWS;
    int j = rand() % COLS;
    if (board[i][j] == 0) {
        board[i][j] = 1;
        num_drops++;
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int i;
    for (i = 0; i < DROPS; i++) {
        drop();
    }
    print_board();
    printf("Number of drops: %d\n", num_drops);
    return 0;
}