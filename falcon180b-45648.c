//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int board[ROWS][COLS];
int count = 0;
int connected = 0;
int top = 0;
int bottom = ROWS - 1;
int left = 0;
int right = COLS - 1;

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void drawBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (x < COLS - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (y < ROWS - 1 && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

int percolate() {
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (board[x][y] == 0 && checkNeighbors(x, y) == 1) {
        board[x][y] = 1;
        connected++;
    }
    return connected;
}

int main() {
    initBoard();
    drawBoard();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        drawBoard();
    }
    printf("Total connected drops: %d\n", connected);
    return 0;
}