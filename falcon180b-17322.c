//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void initBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration(char board[SIZE][SIZE]) {
    int i, j, count;
    char newBoard[SIZE][SIZE];

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;
            if (i > 0 && board[i - 1][j] == '*') count++;
            if (i < SIZE - 1 && board[i + 1][j] == '*') count++;
            if (j > 0 && board[i][j - 1] == '*') count++;
            if (j < SIZE - 1 && board[i][j + 1] == '*') count++;

            if (board[i][j] == '*' && count < 2) {
                newBoard[i][j] = '.';
            } else if (board[i][j] == '.' && count == 3) {
                newBoard[i][j] = '*';
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    char board[SIZE][SIZE];
    int i, j;
    srand(time(NULL));

    initBoard(board);

    for (i = 0; i < 10; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '*';
        }
    }

    while (1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}