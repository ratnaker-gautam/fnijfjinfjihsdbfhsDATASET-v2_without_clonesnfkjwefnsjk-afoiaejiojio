//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int board[ROWS][COLS];
int num_drops;
int drops[DROPS];

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    board[x][y] = 1;
    num_drops++;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y]) count++;
    if (x < ROWS-1 && board[x+1][y]) count++;
    if (y > 0 && board[x][y-1]) count++;
    if (y < COLS-1 && board[x][y+1]) count++;
    if (x > 0 && y > 0 && board[x-1][y-1]) count++;
    if (x > 0 && y < COLS-1 && board[x-1][y+1]) count++;
    if (x < ROWS-1 && y > 0 && board[x+1][y-1]) count++;
    if (x < ROWS-1 && y < COLS-1 && board[x+1][y+1]) count++;
    return count;
}

int main() {
    int i, j, k, x, y, count;
    srand(time(NULL));
    init_board();
    for (i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (board[x][y] == 0) {
            add_drop(x, y);
        }
    }
    for (k = 0; k < 10; k++) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                count = count_neighbors(i, j);
                if (board[i][j] == 1 && count == 3) {
                    board[i][j] = 2;
                } else if (board[i][j] == 1 && count < 2) {
                    board[i][j] = 0;
                }
            }
        }
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (board[i][j] == 2) {
                    add_drop(i, j);
                    board[i][j] = 1;
                }
            }
        }
    }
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
    return 0;
}