//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2 == 0? '.' : '*';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(char board[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == '*') {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration(char board[ROWS][COLS]) {
    char newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (neighbors < 2) {
                newBoard[i][j] = '.';
            } else if (neighbors > 3) {
                newBoard[i][j] = '.';
            } else {
                newBoard[i][j] = '*';
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(0));
    char board[ROWS][COLS];
    initBoard(board);

    while (1) {
        system("clear");
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}