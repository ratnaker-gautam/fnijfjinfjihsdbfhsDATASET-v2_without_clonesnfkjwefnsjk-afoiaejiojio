//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];
bool playerTurn = true; // true for player, false for opponent

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    board[i][j] = 'O'; // Opponent's pieces
                } else if (i > 4) {
                    board[i][j] = 'X'; // Player's pieces
                } else {
                    board[i][j] = '.';
                }
            } else {
                board[i][j] = ' '; // Unusable squares
            }
        }
    }
}

void printBoard() {
    printf("Current Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(int xFrom, int yFrom, int xTo, int yTo) {
    // Basic checking for boundaries and valid moves
    if (xTo < 0 || xTo >= BOARD_SIZE || yTo < 0 || yTo >= BOARD_SIZE) return false;
    if (board[xTo][yTo] != '.') return false;
    if ((playerTurn && board[xFrom][yFrom] != 'X') || (!playerTurn && board[xFrom][yFrom] != 'O')) return false;

    // Move logic: normal move (1 space diagonally) or jump
    int direction = (playerTurn) ? 1 : -1;
    if (xTo - xFrom == direction && abs(yTo - yFrom) == 1) {
        return true; // regular move
    } else if (xTo - xFrom == direction * 2 && abs(yTo - yFrom) == 2) {
        // Check that there is an opponent piece to jump over
        int xMiddle = (xFrom + xTo) / 2;
        int yMiddle = (yFrom + yTo) / 2;

        char middlePiece = board[xMiddle][yMiddle];
        if ((playerTurn && middlePiece == 'O') || (!playerTurn && middlePiece == 'X')) {
            board[xMiddle][yMiddle] = '.'; // Remove jumped piece
            return true; // jump move
        }
    }
    return false; // invalid move
}

void makeMove(int xFrom, int yFrom, int xTo, int yTo) {
    board[xTo][yTo] = board[xFrom][yFrom];
    board[xFrom][yFrom] = '.';
    playerTurn = !playerTurn; // Switch turn
}

bool checkForWin() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'O') return false; // If there's an opponent piece left
        }
    }
    return true; // The opponent has lost
}

int main() {
    initializeBoard();
    printBoard();

    while (true) {
        int xFrom, yFrom, xTo, yTo;

        // Player's turn handling
        printf("%s's turn. Enter your move (xFrom yFrom xTo yTo): ", playerTurn ? "Player" : "Opponent");
        scanf("%d %d %d %d", &xFrom, &yFrom, &xTo, &yTo);

        if (isValidMove(xFrom, yFrom, xTo, yTo)) {
            makeMove(xFrom, yFrom, xTo, yTo);
            printBoard();

            if (checkForWin()) {
                printf("%s wins!\n", playerTurn ? "Opponent" : "Player");
                return 0;
            }
        } else {
            printf("Invalid move. Ensure your input adheres to the rules. Double check your paranoia!\n");
        }
    }

    return 0;
}