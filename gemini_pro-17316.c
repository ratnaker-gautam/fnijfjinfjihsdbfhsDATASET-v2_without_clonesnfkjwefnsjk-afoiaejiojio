//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE -1
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];
int playerTurn = BLACK;

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3) {
                board[i][j] = BLACK;
            } else if (i > 4) {
                board[i][j] = WHITE;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard() {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK) {
                printf("B ");
            } else if (board[i][j] == WHITE) {
                printf("W ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int isMoveValid(int fromRow, int fromCol, int toRow, int toCol) {
    if (board[fromRow][fromCol] == EMPTY || board[fromRow][fromCol] != playerTurn) {
        return 0;
    }

    if (abs(fromRow - toRow) == 1 && abs(fromCol - toCol) == 1) {
        return 1;
    }

    if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;
        if (board[midRow][midCol] != -playerTurn) {
            return 0;
        }
        return 1;
    }

    return 0;
}

void makeMove(int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = EMPTY;

    if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;
        board[midRow][midCol] = EMPTY;
    }

    playerTurn = -playerTurn;
}

int isGameOver() {
    int blackCount = 0;
    int whiteCount = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK) {
                blackCount++;
            } else if (board[i][j] == WHITE) {
                whiteCount++;
            }
        }
    }

    if (blackCount == 0 || whiteCount == 0) {
        return 1;
    }

    return 0;
}

int main() {
    initBoard();
    printBoard();

    while (!isGameOver()) {
        int fromRow, fromCol, toRow, toCol;
        printf("Player %d's turn:\n", playerTurn);
        printf("Enter the coordinates of the piece you want to move (row, column): ");
        scanf("%d %d", &fromRow, &fromCol);
        printf("Enter the coordinates of the square you want to move to (row, column): ");
        scanf("%d %d", &toRow, &toCol);

        if (isMoveValid(fromRow, fromCol, toRow, toCol)) {
            makeMove(fromRow, fromCol, toRow, toCol);
            printBoard();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    if (playerTurn == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}