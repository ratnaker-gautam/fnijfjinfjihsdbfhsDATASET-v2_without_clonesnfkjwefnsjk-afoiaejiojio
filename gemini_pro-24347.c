//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0
#define KING 4

char board[BOARD_SIZE][BOARD_SIZE];
int playerTurn = RED;

void printBoard() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case RED:
                    printf("R ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case KING | RED:
                    printf("KR ");
                    break;
                case KING | BLACK:
                    printf("KB ");
                    break;
                default:
                    printf(". ");
                    break;
            }
        }
        printf("\n");
    }
}

bool validMove(int fromRow, int fromCol, int toRow, int toCol) {
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE) {
        return false;
    }
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return false;
    }
    if (board[fromRow][fromCol] == EMPTY) {
        return false;
    }
    if (board[fromRow][fromCol] == board[toRow][toCol]) {
        return false;
    }
    if (playerTurn == RED && board[fromRow][fromCol] != RED && board[fromRow][fromCol] != KING | RED) {
        return false;
    }
    if (playerTurn == BLACK && board[fromRow][fromCol] != BLACK && board[fromRow][fromCol] != KING | BLACK) {
        return false;
    }
    if (abs(fromRow - toRow) != 1 && abs(fromCol - toCol) != 1) {
        return false;
    }
    if (board[toRow][toCol] != EMPTY) {
        if (abs(fromRow - toRow) != 2 || abs(fromCol - toCol) != 2) {
            return false;
        }
        if (board[(fromRow + toRow) / 2][(fromCol + toCol) / 2] != board[fromRow][fromCol]) {
            return false;
        }
    }
    return true;
}

void makeMove(int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = EMPTY;
    if (toRow == 0 && board[toRow][toCol] == RED) {
        board[toRow][toCol] = KING | RED;
    }
    if (toRow == BOARD_SIZE - 1 && board[toRow][toCol] == BLACK) {
        board[toRow][toCol] = KING | BLACK;
    }
    if (abs(fromRow - toRow) == 2) {
        board[(fromRow + toRow) / 2][(fromCol + toCol) / 2] = EMPTY;
    }
}

bool gameOver() {
    bool redCanMove = false;
    bool blackCanMove = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == RED || board[i][j] == KING | RED) {
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (validMove(i, j, i + k, j + l)) {
                            redCanMove = true;
                        }
                    }
                }
            }
            if (board[i][j] == BLACK || board[i][j] == KING | BLACK) {
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (validMove(i, j, i + k, j + l)) {
                            blackCanMove = true;
                        }
                    }
                }
            }
        }
    }
    return !redCanMove && !blackCanMove;
}

int main() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    board[i][j] = RED;
                } else if (i > 4) {
                    board[i][j] = BLACK;
                } else {
                    board[i][j] = EMPTY;
                }
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
    while (!gameOver()) {
        printBoard();
        printf("%s turn:\n", playerTurn == RED ? "Red" : "Black");
        int fromRow, fromCol, toRow, toCol;
        printf("Enter from row and column: ");
        scanf("%d %d", &fromRow, &fromCol);
        printf("Enter to row and column: ");
        scanf("%d %d", &toRow, &toCol);
        if (validMove(fromRow - 1, fromCol - 1, toRow - 1, toCol - 1)) {
            makeMove(fromRow - 1, fromCol - 1, toRow - 1, toCol - 1);
            playerTurn = playerTurn == RED ? BLACK : RED;
        } else {
            printf("Invalid move!\n");
        }
    }
    printBoard();
    if (playerTurn == RED) {
        printf("Black wins!\n");
    } else {
        printf("Red wins!\n");
    }
    return 0;
}