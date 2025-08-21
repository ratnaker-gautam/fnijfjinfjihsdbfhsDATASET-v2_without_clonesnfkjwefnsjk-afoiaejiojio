//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000

int board[HEIGHT][WIDTH];
int top = 0;
int left = 0;

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void add_drop() {
    int x, y;
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    if (board[y][x] == 0) {
        board[y][x] = 1;
        top = y;
        left = x;
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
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
    init();
    int i;
    for (i = 0; i < DROPS; i++) {
        add_drop();
        print_board();
    }
    return 0;
}