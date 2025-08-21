//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8 // The size of the board
#define EMPTY ' ' // Empty cell representation
#define PLAYER1 'X' // Player 1's pieces
#define PLAYER2 'O' // Player 2's pieces

char board[SIZE][SIZE]; // The game board
int currentPlayer; // Tracks the current player

// Function prototypes
void initializeBoard();
void printBoard();
int movePiece(int srcRow, int srcCol, int destRow, int destCol);
int isValidMove(int srcRow, int srcCol, int destRow, int destCol);
int hasAvailableMoves(char player);
void switchPlayer();

int main() {
    initializeBoard();
    currentPlayer = 1; // Start with Player 1

    while (1) {
        printBoard();
        if (!hasAvailableMoves(currentPlayer == 1 ? PLAYER1 : PLAYER2)) {
            printf("Player %d has no valid moves! Player %d wins!\n", currentPlayer, 3 - currentPlayer);
            break;
        }
        int srcRow, srcCol, destRow, destCol;
        printf("Player %d, enter your move (srcRow srcCol destRow destCol): ", currentPlayer);
        scanf("%d %d %d %d", &srcRow, &srcCol, &destRow, &destCol);
        
        if (movePiece(srcRow, srcCol, destRow, destCol)) {
            switchPlayer();
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = PLAYER1; // Player 1's pieces
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = PLAYER2; // Player 2's pieces
            } else {
                board[i][j] = EMPTY; // Empty cells
            }
        }
    }
}

void printBoard() {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(int srcRow, int srcCol, int destRow, int destCol) {
    if (isValidMove(srcRow, srcCol, destRow, destCol)) {
        board[destRow][destCol] = board[srcRow][srcCol];
        board[srcRow][srcCol] = EMPTY;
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
    char target = board[destRow][destCol];

    if (piece == EMPTY || piece == (currentPlayer == 1 ? PLAYER2 : PLAYER1)) {
        return 0; // No piece to move or trying to move opponent's piece
    }

    if (target != EMPTY) {
        return 0; // Destination occupied
    }

    int rowDiff = destRow - srcRow;
    int colDiff = destCol - srcCol;

    if ((currentPlayer == 1 && rowDiff == 1 && abs(colDiff) == 1) || 
        (currentPlayer == 2 && rowDiff == -1 && abs(colDiff) == 1)) {
        return 1; // Simple move
    }
    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int midRow = (srcRow + destRow) / 2;
        int midCol = (srcCol + destCol) / 2;
        if (board[midRow][midCol] == (currentPlayer == 1 ? PLAYER2 : PLAYER1)) {
            board[midRow][midCol] = EMPTY; // Capture the piece
            return 1; // Capture move
        }
    }
    return 0; // Invalid move
}

int hasAvailableMoves(char player) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) {
                // Check for possible moves
                if (isValidMove(i, j, i + (player == PLAYER1 ? 1 : -1), j + 1) ||
                    isValidMove(i, j, i + (player == PLAYER1 ? 1 : -1), j - 1)) {
                    return 1; // Valid moves found
                }
            }
        }
    }
    return 0; // No valid moves
}

void switchPlayer() {
    currentPlayer = currentPlayer == 1 ? 2 : 1; // Alternate players
}