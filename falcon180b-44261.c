//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initBoard(int board[10][10], int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[10][10], int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate(int board[10][10], int width, int height, int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return;
    }
    if (board[x][y] == 1) {
        board[x][y] = 2;
    } else if (board[x][y] == 0) {
        board[x][y] = 1;
    }
}

int main() {
    int board[10][10];
    int width = 10;
    int height = 10;
    initBoard(board, width, height);
    int numPercolations = 0;
    srand(time(NULL));
    for (int i = 0; i < 1000; i++) {
        int x = rand() % width;
        int y = rand() % height;
        percolate(board, width, height, x, y);
        numPercolations++;
        if (numPercolations % 10 == 0) {
            printBoard(board, width, height);
        }
    }
    return 0;
}