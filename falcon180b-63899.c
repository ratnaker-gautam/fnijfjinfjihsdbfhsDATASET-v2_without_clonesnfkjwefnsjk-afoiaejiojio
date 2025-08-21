//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int board[ROWS][COLS];
int topRow = -1;
int bottomRow = -1;
int numDrops = 0;

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
    topRow = 0;
    bottomRow = ROWS - 1;
}

void printBoard() {
    for (int i = topRow; i <= bottomRow; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int row = rand() % (bottomRow - topRow + 1) + topRow;
    int col = rand() % COLS;

    if (board[row][col] == 0) {
        board[row][col] = 1;
        if (row == topRow) {
            topRow++;
        } else if (row == bottomRow) {
            bottomRow--;
        }
    }
}

int main() {
    initBoard();
    printf("Initial board:\n");
    printBoard();

    for (int i = 0; i < DROPS; i++) {
        percolate();
        if (i % 100 == 0) {
            printf("\nBoard after %d drops:\n", i + 1);
            printBoard();
        }
    }

    printf("\nFinal board after %d drops:\n", DROPS);
    printBoard();

    return 0;
}