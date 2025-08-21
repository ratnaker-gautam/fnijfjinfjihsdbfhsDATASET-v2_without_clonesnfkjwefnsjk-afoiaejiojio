//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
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

void generateBoard() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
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

int checkNeighbors(int x, int y) {
    int neighbors = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        neighbors++;
    }
    if (x < HEIGHT - 1 && board[x + 1][y] == 1) {
        neighbors++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        neighbors++;
    }
    if (y < WIDTH - 1 && board[x][y + 1] == 1) {
        neighbors++;
    }
    return neighbors;
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1 && checkNeighbors(i, j) < 2) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    initBoard();
    generateBoard();
    while (count < N) {
        printBoard();
        percolate();
        count++;
    }
    return 0;
}