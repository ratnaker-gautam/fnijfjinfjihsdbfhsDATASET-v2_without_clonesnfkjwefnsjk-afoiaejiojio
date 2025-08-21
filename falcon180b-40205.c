//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 100

int board[N][N];
int num_filled;
int top, bottom;

void initialize_board() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void initialize_parameters() {
    srand(time(NULL));
    num_filled = rand() % (N * N) + 1;
    top = rand() % N;
    bottom = rand() % N;
}

int is_valid_move(int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= N) {
        return 0;
    }
    if (board[i][j] == 1) {
        return 0;
    }
    return 1;
}

void percolate(int i, int j) {
    board[i][j] = 1;
    num_filled++;
    if (i > 0 && is_valid_move(i - 1, j) && board[i - 1][j] == 0) {
        percolate(i - 1, j);
    }
    if (i < N - 1 && is_valid_move(i + 1, j) && board[i + 1][j] == 0) {
        percolate(i + 1, j);
    }
    if (j > 0 && is_valid_move(i, j - 1) && board[i][j - 1] == 0) {
        percolate(i, j - 1);
    }
    if (j < N - 1 && is_valid_move(i, j + 1) && board[i][j + 1] == 0) {
        percolate(i, j + 1);
    }
}

int main() {
    initialize_board();
    initialize_parameters();
    percolate(top, bottom);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}