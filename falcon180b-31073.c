//Falcon-180B DATASET v1.0 Category: Table Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3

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

int checkWin(char board[ROWS][COLS], char mark) {
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) {
            return 1;
        }
    }

    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == mark && board[1][j] == mark && board[2][j] == mark) {
            return 1;
        }
    }

    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
        return 1;
    }

    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int player = 1;
    while (1) {
        system("clear");
        printBoard(board);

        int row, col;
        if (player % 2 == 1) {
            player++;
            printf("Player %d's turn\n", player);
            row = rand() % ROWS;
            col = rand() % COLS;
            while (board[row][col]!= '-') {
                row = rand() % ROWS;
                col = rand() % COLS;
            }
            board[row][col] = 'X';
        } else {
            player++;
            printf("Player %d's turn\n", player);
            row = rand() % ROWS;
            col = rand() % COLS;
            while (board[row][col]!= '-') {
                row = rand() % ROWS;
                col = rand() % COLS;
            }
            board[row][col] = 'O';
        }

        if (checkWin(board, 'X')) {
            printf("Player 1 wins!\n");
            break;
        } else if (checkWin(board, 'O')) {
            printf("Player 2 wins!\n");
            break;
        } else if (player == 100) {
            printf("It's a draw.\n");
            break;
        }
    }

    return 0;
}