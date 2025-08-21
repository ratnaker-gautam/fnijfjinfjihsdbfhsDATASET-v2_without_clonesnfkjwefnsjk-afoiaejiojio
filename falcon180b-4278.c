//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 200

int board[HEIGHT][WIDTH];

void initBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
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

int countAdjDrops(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (x < HEIGHT - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y < WIDTH - 1 && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return;
    }
    if (board[x][y] == 0) {
        board[x][y] = 1;
        printBoard();
    } else if (board[x][y] == 1) {
        int adjCount = countAdjDrops(x, y);
        if (adjCount == 1) {
            board[x][y] = 2;
        } else if (adjCount > 1) {
            board[x][y] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int i;
    for (i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        percolate(x, y);
    }
    return 0;
}