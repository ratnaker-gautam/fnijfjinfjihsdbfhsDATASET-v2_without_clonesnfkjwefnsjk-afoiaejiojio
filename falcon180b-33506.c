//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define T 100 // number of time steps

// function to initialize the system to all empty sites
void init(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

// function to check if a site is occupied
int check(int board[N][N], int x, int y) {
    return board[x][y];
}

// function to update the board with new percolation
void update(int board[N][N], int x, int y) {
    board[x][y] = 1;
}

// function to check if percolation occurs
int percolates(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (check(board, i, 0) == 1) {
            return 1;
        }
    }
    for (j = 0; j < N; j++) {
        if (check(board, 0, j) == 1) {
            return 1;
        }
    }
    return 0;
}

// function to perform a Monte Carlo simulation of percolation
void simulation(int board[N][N]) {
    int x, y, count = 0;
    srand(time(NULL));
    for (int t = 0; t < T; t++) {
        int i = rand() % N;
        int j = rand() % N;
        if (check(board, i, j) == 0) {
            update(board, i, j);
            count++;
        }
    }
    printf("Percolation occurs in %d time steps.\n", count);
}

int main() {
    int board[N][N];
    init(board);
    simulation(board);
    return 0;
}