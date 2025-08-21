//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 1000
#define THRESHOLD 3

int board[HEIGHT][WIDTH];
int drops;
int threshold;

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countAdjacentDrops(int x, int y) {
    int count = 0;

    if (x > 0 && board[x - 1][y] == 1) count++;
    if (x < WIDTH - 1 && board[x + 1][y] == 1) count++;
    if (y > 0 && board[x][y - 1] == 1) count++;
    if (y < HEIGHT - 1 && board[x][y + 1] == 1) count++;

    return count;
}

int main() {
    srand(time(NULL));

    initBoard();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;

        if (board[x][y] == 0) {
            board[x][y] = 1;
            drops++;

            if (countAdjacentDrops(x, y) >= threshold) {
                board[x][y] = -1;
            }
        }
    }

    printBoard();

    return 0;
}