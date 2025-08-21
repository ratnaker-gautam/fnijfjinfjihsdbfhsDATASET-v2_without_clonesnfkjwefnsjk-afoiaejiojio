//Falcon-180B DATASET v1.0 Category: Table Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY '.'
#define X 'X'
#define O 'O'
#define MAX_MOVES 9

void drawBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isBoardFull(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int getValidMove(char board[ROWS][COLS], int move) {
    int row = move / COLS;
    int col = move % COLS;

    if (row >= 0 && row < ROWS && col >= 0 && col < COLS && board[row][col] == EMPTY) {
        return move;
    }

    return -1;
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};
    int moves = 0;
    int currentPlayer = 1;

    while (!isBoardFull(board) && moves < MAX_MOVES) {
        printf("Player %d's turn:\n", currentPlayer);
        drawBoard(board);
        int move;
        do {
            move = rand() % 9;
        } while ((move = getValidMove(board, move)) == -1);

        board[move / COLS][move % COLS] = (currentPlayer == 1)? X : O;
        moves++;

        if (isBoardFull(board)) {
            printf("Game over! Player %d wins!\n", currentPlayer);
            break;
        } else if (moves == MAX_MOVES) {
            printf("Game over! It's a draw.\n");
            break;
        }

        currentPlayer = (currentPlayer == 1)? 2 : 1;
    }

    return 0;
}