//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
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

int isMatch(char board[ROWS][COLS], int row, int col) {
    if (board[row][col] == board[row][col + 1] && board[row][col + 1] == board[row + 1][col] && board[row + 1][col] == board[row + 1][col + 1]) {
        return 1;
    } else if (board[row][col] == board[row + 1][col] && board[row + 1][col] == board[row][col + 1] && board[row][col + 1] == board[row + 1][col + 1]) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(0));
    char board[ROWS][COLS];
    initBoard(board);
    int matches = 0;

    while (matches < 8) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (board[row][col] == '-') {
            board[row][col] = rand() % 9 + 1 + '0';
        }
    }

    printBoard(board);

    int row, col;
    scanf("%d %d", &row, &col);

    while (board[row][col]!= '-') {
        row = rand() % ROWS;
        col = rand() % COLS;
    }

    board[row][col] = rand() % 9 + 1 + '0';
    printBoard(board);

    while (1) {
        int choice;
        scanf("%d", &choice);
        row = choice / COLS;
        col = choice % COLS;

        if (board[row][col] == '-') {
            continue;
        }

        if (isMatch(board, row, col)) {
            matches++;
            board[row][col] = '-';
            board[row + 1][col + 1] = '-';
            printBoard(board);
        } else {
            board[row][col] = '-';
            printBoard(board);
        }

        if (matches == 8) {
            printf("Congratulations! You won!\n");
            break;
        }
    }

    return 0;
}