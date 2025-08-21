//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 4

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);
    int numOfMatches = 0;

    for (int i = 0; i < ROWS * COLS / 2; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        while (board[row][col]!= '-') {
            row = rand() % ROWS;
            col = rand() % COLS;
        }
        board[row][col] = i + 1;
    }

    while (numOfMatches < ROWS * COLS / 2) {
        int row1, col1, row2, col2;
        int match = 0;
        printf("Board:\n");
        printBoard(board);
        scanf("%d %d", &row1, &col1);
        scanf("%d %d", &row2, &col2);

        if (board[row1][col1] == board[row2][col2]) {
            match = 1;
            board[row1][col1] = board[row2][col2] = '-';
            numOfMatches += 2;
        } else {
            board[row1][col1] = board[row2][col2] = '-';
        }

        if (numOfMatches == ROWS * COLS / 2) {
            printf("Congratulations! You won!\n");
        }
    }

    return 0;
}