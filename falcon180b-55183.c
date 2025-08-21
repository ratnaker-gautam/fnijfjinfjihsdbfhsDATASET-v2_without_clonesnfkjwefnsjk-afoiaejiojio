//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define HEIGHT 20
#define WIDTH 30
#define DROPS 500
#define THRESHOLD 3

int main() {
    int board[HEIGHT][WIDTH];
    int i, j, k, x, y;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
    for (k = 0; k < DROPS; k++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (board[x][y] == 0) {
            board[x][y] = 1;
            if (check_neighbors(board, x, y) >= THRESHOLD) {
                board[x][y] = 0;
            }
        }
    }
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
    return 0;
}

int check_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) {
        count++;
    }
    if (x < HEIGHT-1 && board[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y-1] == 1) {
        count++;
    }
    if (y < WIDTH-1 && board[x][y+1] == 1) {
        count++;
    }
    return count;
}