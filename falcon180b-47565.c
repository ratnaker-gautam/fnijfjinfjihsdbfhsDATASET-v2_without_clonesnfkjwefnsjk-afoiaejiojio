//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int board[ROWS][COLS];
int drops = 0;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void draw_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;

    if (y > 0 && board[x][y-1] == 1) {
        count++;
    }

    if (x > 0 && board[x-1][y] == 1) {
        count++;
    }

    if (y < COLS - 1 && board[x][y+1] == 1) {
        count++;
    }

    if (x < ROWS - 1 && board[x+1][y] == 1) {
        count++;
    }

    return count;
}

int main() {
    srand(time(NULL));

    init_board();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (board[x][y] == 0 && count_neighbors(x, y) == 3) {
            board[x][y] = 1;
        }
    }

    draw_board();

    return 0;
}