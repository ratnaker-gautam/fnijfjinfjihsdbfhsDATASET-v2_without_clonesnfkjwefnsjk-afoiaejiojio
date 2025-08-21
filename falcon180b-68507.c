//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];
int num_filled;
int cluster_size;
int cluster_count;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
    num_filled = 0;
    cluster_size = 0;
    cluster_count = 0;
}

void display_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && board[i - 1][j] == 1) {
        count++;
    }
    if (i < ROWS - 1 && board[i + 1][j] == 1) {
        count++;
    }
    if (j > 0 && board[i][j - 1] == 1) {
        count++;
    }
    if (j < COLS - 1 && board[i][j + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0 && check_neighbors(i, j) == 1) {
                board[i][j] = 1;
                num_filled++;
            }
        }
    }
}

int main() {
    init_board();
    display_board();
    percolate();
    display_board();
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}