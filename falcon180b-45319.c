//Falcon-180B DATASET v1.0 Category: Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY '.'
#define X 'X'
#define O 'O'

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
    int currentPlayer = 1;
    int moves = 0;

    while (!isBoardFull(board)) {
        system("clear");
        drawBoard(board);
        printf("Player %d's turn.\n", currentPlayer);
        int move;
        do {
            move = rand() % 9;
        } while (getValidMove(board, move) == -1);
        board[move / 3][move % 3] = (currentPlayer == 1)? X : O;
        currentPlayer = (currentPlayer == 1)? 2 : 1;
        moves++;
    }

    if (moves % 2 == 0) {
        printf("Tie game!\n");
    } else {
        printf("Player %d wins!\n", (currentPlayer == 1)? 1 : 2);
    }

    return 0;
}