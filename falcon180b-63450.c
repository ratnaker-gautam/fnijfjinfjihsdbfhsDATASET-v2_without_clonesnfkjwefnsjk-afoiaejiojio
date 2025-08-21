//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 3
#define COL 4

int board[ROW][COL] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};

void initBoard() {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            board[i][j] = -1;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isMatch(int a, int b) {
    return (a == b);
}

void flipCard(int row, int col) {
    if (board[row][col] == -1) {
        board[row][col] = 1;
    } else {
        board[row][col] = -1;
    }
}

int countMatches() {
    int count = 0;
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    int i, j, k, count;
    srand(time(NULL));
    initBoard();
    printBoard();
    for (k = 0; k < 12; k++) {
        i = rand() % ROW;
        j = rand() % COL;
        flipCard(i, j);
        printBoard();
        if (countMatches() == 12) {
            printf("You win!\n");
            break;
        }
    }
    return 0;
}