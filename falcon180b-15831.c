//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int board[ROWS][COLS];
int num_drops;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    board[x][y] = 1;
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                if (i > 0 && board[i-1][j] == 1) {
                    board[i][j] = 0;
                    board[i-1][j] = 0;
                } else if (i < ROWS-1 && board[i+1][j] == 1) {
                    board[i][j] = 0;
                    board[i+1][j] = 0;
                } else if (j > 0 && board[i][j-1] == 1) {
                    board[i][j] = 0;
                    board[i][j-1] = 0;
                } else if (j < COLS-1 && board[i][j+1] == 1) {
                    board[i][j] = 0;
                    board[i][j+1] = 0;
                }
            }
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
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
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (board[x][y] == 0) {
            add_drop(x, y);
            num_drops++;
        }
    }
    printf("Dropping %d drops...\n", num_drops);
    print_board();
    percolate();
    print_board();
    return 0;
}