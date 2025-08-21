//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

// Function prototypes
void initBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
int countAdjacentDrops(int r, int c, char board[ROWS][COLS]);
void percolate(int r, int c, char board[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int drops = 0;
    while (drops < DROPS) {
        int r = rand() % ROWS;
        int c = rand() % COLS;

        if (board[r][c] == '.' && countAdjacentDrops(r, c, board) == 0) {
            board[r][c] = '*';
            drops++;
        }
    }

    printBoard(board);

    return 0;
}

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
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

int countAdjacentDrops(int r, int c, char board[ROWS][COLS]) {
    int count = 0;

    if (r > 0 && board[r - 1][c] == '*') {
        count++;
    }

    if (c > 0 && board[r][c - 1] == '*') {
        count++;
    }

    if (r < ROWS - 1 && board[r + 1][c] == '*') {
        count++;
    }

    if (c < COLS - 1 && board[r][c + 1] == '*') {
        count++;
    }

    return count;
}

void percolate(int r, int c, char board[ROWS][COLS]) {
    if (r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == '.') {
        board[r][c] = '*';
    }
}