//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void drawBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void generateMaze(char board[ROWS][COLS]) {
    int x, y;
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == '.') {
                x = rand() % 2;
                y = rand() % 2;
                if (x == 0 && y == 0) {
                    board[i][j] = 'X';
                } else if (x == 0 && y == 1) {
                    board[i][j] = '-';
                } else if (x == 1 && y == 0) {
                    board[i][j] = '|';
                } else {
                    board[i][j] = '\\';
                }
            }
        }
    }
}

int main() {
    char board[ROWS][COLS];
    initBoard(board);
    generateMaze(board);
    drawBoard(board);
    return 0;
}