//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 1000
#define THRESHOLD 3

int board[HEIGHT][WIDTH];
int count = 0;

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void drawBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    if (board[y][x] == 1) {
        board[y][x] = 2;
        count++;
    }
}

void checkForPercolation() {
    for (int i = 0; i < HEIGHT; i++) {
        if (board[i][0] == 2 && board[i][WIDTH-1] == 2) {
            printf("Percolation occurred at %d drops.\n", count);
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (board[y][x] == 0) {
            board[y][x] = 1;
        }
    }
    drawBoard();
    while (1) {
        checkForPercolation();
        percolate(0, HEIGHT-1);
        drawBoard();
        usleep(100000);
    }
    return 0;
}