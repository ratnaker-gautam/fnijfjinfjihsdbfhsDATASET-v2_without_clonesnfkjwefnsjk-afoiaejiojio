//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];
int playerTurn = 1;

void initializeBoard() {
    // Set up empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '.';
        }
    }
    
    // Set up player pieces
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            board[i][j] = 'B';  // Black pieces
        }
    }
    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            board[i][j] = 'R';  // Red pieces
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int srcX, int srcY, int destX, int destY) {
    if (srcX >= BOARD_SIZE || srcY >= BOARD_SIZE || destX >= BOARD_SIZE || destY >= BOARD_SIZE)
        return 0; // Out of bounds
    if (board[srcX][srcY] == '.' || board[destX][destY] != '.')
        return 0; // Invalid source or destination not empty
    if ((playerTurn == 1 && board[srcX][srcY] != 'R') || (playerTurn == 2 && board[srcX][srcY] != 'B'))
        return 0; // Not player's turn or wrong piece

    // Check if moving diagonally
    if (abs(destX - srcX) == 1 && abs(destY - srcY) == 1)
        return 1; // Valid simple move
    if (abs(destX - srcX) == 2 && abs(destY - srcY) == 2) {
        int jumpX = (srcX + destX) / 2;
        int jumpY = (srcY + destY) / 2;
        char jumpedPiece = board[jumpX][jumpY];
        if ((playerTurn == 1 && jumpedPiece == 'B') || (playerTurn == 2 && jumpedPiece == 'R'))
            return 1; // Valid jump
    }
    return 0; // Invalid move
}

void performMove(int srcX, int srcY, int destX, int destY) {
    board[destX][destY] = board[srcX][srcY]; // Move the piece
    board[srcX][srcY] = '.'; // Empty the source
    if (abs(destX - srcX) == 2) { // Jump move
        int jumpX = (srcX + destX) / 2;
        int jumpY = (srcY + destY) / 2;
        board[jumpX][jumpY] = '.'; // Remove jumped piece
    }
}

int checkGameOver() {
    int blackPieces = 0;
    int redPieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'B') blackPieces++;
            if (board[i][j] == 'R') redPieces++;
        }
    }
    return blackPieces == 0 || redPieces == 0;
}

int main() {
    initializeBoard();
    printBoard();
    
    while (1) {
        printf("Player %d's turn!\n", playerTurn);
        int srcX, srcY, destX, destY;
        printf("Enter your move (srcX srcY destX destY): ");
        scanf("%d %d %d %d", &srcX, &srcY, &destX, &destY);
        
        if (isValidMove(srcX, srcY, destX, destY)) {
            performMove(srcX, srcY, destX, destY);
            printBoard();
            if (checkGameOver()) {
                printf("Game over! Player %d wins!\n", playerTurn);
                break;
            }
            playerTurn = 3 - playerTurn; // Switch between Player 1 and 2
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}