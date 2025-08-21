//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int board[SIZE][SIZE];
int num_filled;
int num_percolated;

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    num_filled = 0;
    num_percolated = 0;
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j]) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void checkForPercolation() {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] && board[i][SIZE-1]) {
            printf("Percolation from top to bottom.\n");
            num_percolated++;
        }
        if (board[0][i] && board[SIZE-1][i]) {
            printf("Percolation from left to right.\n");
            num_percolated++;
        }
    }
    if (num_percolated == 0) {
        printf("No percolation found.\n");
    }
}

int main() {
    initBoard();
    printf("Initial board:\n");
    printBoard();
    checkForPercolation();
    return 0;
}