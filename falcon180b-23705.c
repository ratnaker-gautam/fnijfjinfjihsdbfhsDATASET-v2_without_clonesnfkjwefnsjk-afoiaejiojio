//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void init(int board[SIZE][SIZE], int top, int bottom, int left, int right) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    board[top][left] = 1;
    board[bottom][right] = 1;
}

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate(int board[SIZE][SIZE]) {
    int i, j, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No percolation.\n");
    } else if (count == SIZE * SIZE) {
        printf("Complete percolation.\n");
    } else {
        printf("Partial percolation: %d of %d.\n", count, SIZE * SIZE);
    }
}

int main() {
    int board[SIZE][SIZE];
    int top, bottom, left, right;
    srand(time(NULL));
    top = rand() % SIZE;
    bottom = rand() % SIZE;
    left = rand() % SIZE;
    right = rand() % SIZE;
    init(board, top, bottom, left, right);
    printBoard(board);
    percolate(board);
    return 0;
}