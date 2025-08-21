//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define BLACK 'b'
#define WHITE 'w'
#define EMPTY '.'

char board[SIZE][SIZE];
char currentPlayer;

void initBoard() {
    memset(board, EMPTY, sizeof(board));

    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            board[i][j] = WHITE; // White pieces
        }
    }

    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            board[i][j] = BLACK; // Black pieces
        }
    }
}

void printBoard() {
    system("clear");
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("Current Player: %c\n", currentPlayer);
}

bool isValidMove(int srcX, int srcY, int destX, int destY) {
    if (destX < 0 || destX >= SIZE || destY < 0 || destY >= SIZE) return false;
    if (board[destX][destY] != EMPTY) return false;

    if (currentPlayer == WHITE) {
        if (srcX - 1 == destX && (srcY - 1 == destY || srcY + 1 == destY)) {
            return true; // Regular move for white
        }
        if (srcX - 2 == destX && (srcY - 2 == destY || srcY + 2 == destY) &&
            board[srcX - 1][(srcY + destY) / 2] == BLACK) {
            return true; // Capture move for white
        }
    } else if (currentPlayer == BLACK) {
        if (srcX + 1 == destX && (srcY - 1 == destY || srcY + 1 == destY)) {
            return true; // Regular move for black
        }
        if (srcX + 2 == destX && (srcY - 2 == destY || srcY + 2 == destY) &&
            board[srcX + 1][(srcY + destY) / 2] == WHITE) {
            return true; // Capture move for black
        }
    }

    return false;
}

void makeMove(int srcX, int srcY, int destX, int destY) {
    if (isValidMove(srcX, srcY, destX, destY)) {
        board[destX][destY] = currentPlayer;
        board[srcX][srcY] = EMPTY;

        // Check for capture
        if (abs(srcX - destX) == 2) {
            int capturedX = (srcX + destX) / 2;
            int capturedY = (srcY + destY) / 2;
            board[capturedX][capturedY] = EMPTY;
        }
        currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
    } else {
        printf("Invalid move! Try again.\n");
    }
}

void getMove(int *srcX, int *srcY, int *destX, int *destY) {
    printf("Enter your move (format: srcX srcY destX destY): ");
    scanf("%d %d %d %d", srcX, srcY, destX, destY);
}

bool hasValidMoves() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == currentPlayer) {
                for (int x = -2; x <= 2; x += 2) {
                    for (int y = -2; y <= 2; y += 2) {
                        if (isValidMove(i, j, i + x, j + y)) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    initBoard();
    currentPlayer = WHITE;

    while (true) {
        printBoard();

        if (!hasValidMoves()) {
            printf("No valid moves for %c! Game Over!\n", currentPlayer);
            break;
        }

        int srcX, srcY, destX, destY;
        getMove(&srcX, &srcY, &destX, &destY);
        makeMove(srcX, srcY, destX, destY);
    }

    return 0;
}