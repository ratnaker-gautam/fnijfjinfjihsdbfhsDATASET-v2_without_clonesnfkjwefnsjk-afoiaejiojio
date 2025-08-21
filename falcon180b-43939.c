//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000

int board[HEIGHT][WIDTH];
int count = 0;
int x, y;
int top, bottom, left, right;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
    board[0][0] = 1;
    board[HEIGHT - 1][WIDTH - 1] = 1;
    top = 0;
    bottom = HEIGHT - 1;
    left = 0;
    right = WIDTH - 1;
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && board[i - 1][j] == 1) {
        count++;
    }
    if (i < HEIGHT - 1 && board[i + 1][j] == 1) {
        count++;
    }
    if (j > 0 && board[i][j - 1] == 1) {
        count++;
    }
    if (j < WIDTH - 1 && board[i][j + 1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_board();
    while (count < DROPS) {
        int i = rand() % HEIGHT;
        int j = rand() % WIDTH;
        if (board[i][j] == 0 && i >= top && i <= bottom && j >= left && j <= right) {
            board[i][j] = 1;
            count++;
        }
    }
    printf("Percolation Simulation\n");
    print_board();
    return 0;
}