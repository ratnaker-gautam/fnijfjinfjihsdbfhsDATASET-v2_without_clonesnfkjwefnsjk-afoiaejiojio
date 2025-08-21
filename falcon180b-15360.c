//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define P 0.5
#define N_DROPS 1000

int board[HEIGHT][WIDTH];

void init_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void draw_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                for (k = -1; k <= 1; k++) {
                    if (i + k >= 0 && i + k < HEIGHT && board[i + k][j] == 0) {
                        board[i + k][j] = 1;
                    }
                }
                for (k = -1; k <= 1; k++) {
                    if (j + k >= 0 && j + k < WIDTH && board[i][j + k] == 0) {
                        board[i][j + k] = 1;
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int i;
    for (i = 0; i < N_DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (board[x][y] == 0) {
            board[x][y] = 1;
        }
    }
    draw_board();
    percolate();
    draw_board();
    return 0;
}