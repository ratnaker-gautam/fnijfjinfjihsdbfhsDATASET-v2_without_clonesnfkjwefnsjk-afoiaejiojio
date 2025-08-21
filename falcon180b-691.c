//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 20
#define WIDTH 40
#define P 0.5
#define N 6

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
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

void percolate(int x, int y) {
    if (!isValid(x, y)) {
        return;
    }

    if (board[x][y] == 0) {
        board[x][y] = 1;
        count++;
    }

    if (x > 0 && board[x - 1][y] == 0) {
        percolate(x - 1, y);
    }

    if (x < HEIGHT - 1 && board[x + 1][y] == 0) {
        percolate(x + 1, y);
    }

    if (y > 0 && board[x][y - 1] == 0) {
        percolate(x, y - 1);
    }

    if (y < WIDTH - 1 && board[x][y + 1] == 0) {
        percolate(x, y + 1);
    }
}

int main() {
    srand(time(NULL));

    initBoard();

    for (int i = 0; i < N; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;

        if (board[x][y] == 0) {
            board[x][y] = 1;
            count++;
        }
    }

    drawBoard();

    printf("Total number of sites: %d\n", count);

    return 0;
}