//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

char board[SIZE][SIZE];
char player1 = 'X'; // Player 1
char player2 = 'O'; // Player 2
int currentPlayer = 1;

// Function prototypes
void initializeBoard();
void printBoard();
int movePiece(int srcRow, int srcCol, int destRow, int destCol);
int isValidMove(int srcRow, int srcCol, int destRow, int destCol);
int hasValidMoves(char player);
void togglePlayer();

int main() {
    initializeBoard();
    int srcRow, srcCol, destRow, destCol;

    while (1) {
        printBoard();
        if (!hasValidMoves(currentPlayer == 1 ? player1 : player2)) {
            printf("Player %d has no valid moves! Player %d wins!\n", currentPlayer == 1 ? 2 : 1, currentPlayer);
            break;
        }

        printf("Player %d's turn(%c). Enter source coordinates (row col): ", currentPlayer, currentPlayer == 1 ? player1 : player2);
        scanf("%d %d", &srcRow, &srcCol);
        printf("Enter destination coordinates (row col): ");
        scanf("%d %d", &destRow, &destCol);

        if (movePiece(srcRow, srcCol, destRow, destCol)) {
            togglePlayer();
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}

void initializeBoard() {
    memset(board, ' ', sizeof(board)); // Initialize board with spaces
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            board[i][j] = player1; // Player 1 pieces
        }
    }
    for (int i = 5; i < SIZE; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            board[i][j] = player2; // Player 2 pieces
        }
    }
}

void printBoard() {
    printf("\n  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int movePiece(int srcRow, int srcCol, int destRow, int destCol) {
    if (isValidMove(srcRow, srcCol, destRow, destCol)) {
        board[destRow][destCol] = board[srcRow][srcCol];
        board[srcRow][srcCol] = ' ';
        return 1; // Move successful
    }
    return 0; // Move failed
}

int isValidMove(int srcRow, int srcCol, int destRow, int destCol) {
    if (srcRow < 0 || srcRow >= SIZE || srcCol < 0 || srcCol >= SIZE ||
        destRow < 0 || destRow >= SIZE || destCol < 0 || destCol >= SIZE) {
        return 0; // Out of bounds
    }

    char piece = board[srcRow][srcCol];
    if (piece == ' ') return 0; // No piece at source

    // Checking for correct player piece
    if ((currentPlayer == 1 && piece != player1) || (currentPlayer == 2 && piece != player2)) {
        return 0; // Invalid piece
    }

    // Ensure move follows the diagonal rules
    if (abs(destRow - srcRow) != abs(destCol - srcCol) || abs(destRow - srcRow) > 2) {
        return 0; // Invalid diagonal move
    }

    if (abs(destRow - srcRow) == 1) {
        return board[destRow][destCol] == ' '; // Move to empty space
    }

    if (abs(destRow - srcRow) == 2) {
        int middleRow = (srcRow + destRow) / 2;
        int middleCol = (srcCol + destCol) / 2;
        return board[destRow][destCol] == ' ' && 
               (board[middleRow][middleCol] == (currentPlayer == 1 ? player2 : player1)); // Capture move
    }

    return 0; // Default invalid
}

int hasValidMoves(char player) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == player) {
                // Check all potential moves for the piece
                for (int dr = -2; dr <= 2; dr += 2) {
                    for (int dc = -2; dc <= 2; dc += 2) {
                        if (isValidMove(r, c, r + dr, c + dc)) {
                            return 1; // Valid move found
                        }
                    }
                }
            }
        }
    }
    return 0; // No valid moves
}

void togglePlayer() {
    currentPlayer = (currentPlayer == 1) ? 2 : 1; // Toggle the player
}