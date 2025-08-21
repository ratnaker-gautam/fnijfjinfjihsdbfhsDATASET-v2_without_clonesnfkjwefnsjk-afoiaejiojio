//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int board[HEIGHT][WIDTH];
int drops;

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
                printf(".");
            }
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

void percolate(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    if (board[y][x] == 1) {
        board[y][x] = 2;
        drops--;
    }
}

void drop() {
    int x, y;
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    if (board[y][x] == 0) {
        board[y][x] = 1;
        drops++;
        if (drops >= DROPS) {
            printf("The water has reached the bottom!\n");
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int x, y;
    int i;
    for (i = 0; i < DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        while (countAdjacentDrops(x, y) < THRESHOLD) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }
        drop();
    }
    while (drops > 0) {
        printBoard();
        percolate(19, 0);
        percolate(19, WIDTH - 1);
        percolate(0, 0);
        percolate(0, HEIGHT - 1);
        percolate(WIDTH - 1, 0);
        percolate(WIDTH - 1, HEIGHT - 1);
        drops -= 6;
    }
    return 0;
}