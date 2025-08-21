//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];
char currentPlayer = 'X';

void initializeBoard() {
    // Set up the board with empty spaces, player pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) { // Only fill the dark squares
                if (i < 3) {
                    board[i][j] = 'O'; // Player O pieces
                } else if (i > 4) {
                    board[i][j] = 'X'; // Player X pieces
                } else {
                    board[i][j] = '.'; // Empty square
                }
            } else {
                board[i][j] = ' '; // Light squares
            }
        }
    }
}

void printBoard() {
    // Display the current state of the board
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int srcRow, int srcCol, int destRow, int destCol) {
    // Validate the move for Checkers rules
    if (destRow < 0 || destRow >= BOARD_SIZE || destCol < 0 || destCol >= BOARD_SIZE) {
        return 0; // Move out of bounds
    }
    if (board[destRow][destCol] != '.') {
        return 0; // Destination not empty
    }
    int rowDiff = destRow - srcRow;
    int colDiff = destCol - srcCol;

    // Check if the move is valid (normal or capture)
    if (currentPlayer == 'X') {
        if (rowDiff == -1 && (colDiff == 1 || colDiff == -1)) {
            return 1; // Normal Move
        } else if (rowDiff == -2) {
            if (colDiff == 2 || colDiff == -2) {
                if (board[srcRow - 1][srcCol + (colDiff / 2)] == 'O') {
                    return 1; // Capture Move
                }
            }
        }
    } else {
        if (rowDiff == 1 && (colDiff == 1 || colDiff == -1)) {
            return 1; // Normal Move
        } else if (rowDiff == 2) {
            if (colDiff == 2 || colDiff == -2) {
                if (board[srcRow + 1][srcCol + (colDiff / 2)] == 'X') {
                    return 1; // Capture Move
                }
            }
        }
    }
    return 0; // Invalid Move
}

void makeMove(int srcRow, int srcCol, int destRow, int destCol) {
    // Perform the move on the board
    board[destRow][destCol] = currentPlayer; // Move player's piece
    board[srcRow][srcCol] = '.'; // Empty the source square

    // Check for a capture
    if (abs(destRow - srcRow) == 2) {
        int middleRow = (srcRow + destRow) / 2;
        int middleCol = (srcCol + destCol) / 2;
        board[middleRow][middleCol] = '.'; // Remove captured piece
    }
}

int main() {
    initializeBoard();
    int srcRow, srcCol, destRow, destCol;
    char srcColChar, destColChar;

    while (1) {
        printBoard();
        printf("Player %c's turn. Enter move (e.g. A3 B4 or A6 B5): ", currentPlayer);
        scanf(" %c%d %c%d", &srcColChar, &srcRow, &destColChar, &destRow);
        
        srcCol = srcColChar - 'A';
        destCol = destColChar - 'A';
        srcRow -= 1; // Adjust for zero index
        destRow -= 1; // Adjust for zero index

        if (isValidMove(srcRow, srcCol, destRow, destCol)) {
            makeMove(srcRow, srcCol, destRow, destCol);
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X'; // Switch player
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    return 0;
}