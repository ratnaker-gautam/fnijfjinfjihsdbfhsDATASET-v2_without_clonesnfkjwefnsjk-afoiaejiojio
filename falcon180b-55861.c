//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 1000
#define ROWS 10
#define COLS 10

int board[ROWS][COLS];
int drops[DROPS];
int count = 0;

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void initDrops() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        drops[i] = rand() % (ROWS * COLS);
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (board[x][y] == 0) {
        board[x][y] = 1;
        count++;
    }
}

void simulate() {
    for (int i = 0; i < DROPS; i++) {
        percolate(drops[i] / COLS, drops[i] % COLS);
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                printf(". ");
            } else {
                printf("#. ");
            }
        }
        printf("\n");
    }
}

int main() {
    initBoard();
    initDrops();
    simulate();
    printf("Percolation simulation completed.\n");
    printf("Number of percolations: %d\n", count);
    printf("Press enter to exit.\n");
    getchar();
    return 0;
}