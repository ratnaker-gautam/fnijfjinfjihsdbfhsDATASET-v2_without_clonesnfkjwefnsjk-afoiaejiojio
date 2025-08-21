//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000

int board[HEIGHT][WIDTH];
int drops = 0;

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
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdjDrops(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) count++;
    if (x < HEIGHT-1 && board[x+1][y] == 1) count++;
    if (y > 0 && board[x][y-1] == 1) count++;
    if (y < WIDTH-1 && board[x][y+1] == 1) count++;
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) return;
    if (board[x][y] == 1) {
        board[x][y] = 0;
        drops++;
    } else if (board[x][y] == 0 && countAdjDrops(x, y) == 3) {
        board[x][y] = 1;
        drops++;
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        percolate(x, y);
    }
    drawBoard();
    printf("Drops: %d\n", drops);
    return 0;
}