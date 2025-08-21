//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];
char currentPlayer = 'X';

// Function to initialize the checkers board
void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i % 2 == j % 2) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'O'; // Player O pieces
            } else if (i > 4) {
                board[i][j] = 'X'; // Player X pieces
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

// Function to print the checkers board
void printBoard() {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int isValidMove(int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0; // Move out of bounds
    }

    if (board[endX][endY] != ' ') {
        return 0; // The destination must be empty
    }

    // Simple diagonal move logic
    if ((endX == startX + 1 || endX == startX - 1) && (endY == startY + 1 || endY == startY - 1)) {
        return 1; // Valid move
    }

    // Capture logic (must jump over an opponent piece)
    if ((endX == startX + 2 || endX == startX - 2) && (endY == startY + 2 || endY == startY - 2)) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        if (board[midX][midY] != ' ' && board[midX][midY] != currentPlayer) {
            return 1; // Valid capture
        }
    }

    return 0; // Not a valid move
}

// Function to perform the move
void performMove(int startX, int startY, int endX, int endY) {
    if (isValidMove(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY] = ' ';
        
        // Handle capture
        if (abs(endX - startX) == 2) {
            int midX = (startX + endX) / 2;
            int midY = (startY + endY) / 2;
            board[midX][midY] = ' '; // Remove the captured piece
        }
        
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X'; // Switch player
    } else {
        printf("Invalid move!\n");
    }
}

// Function to convert board coordinates to array indices
void getCoordinates(char col, int row, int *x, int *y) {
    *x = row - 1; // Adjust for array index
    *y = col - 'A'; // Convert char to index
}

// Main game loop
int main() {
    char colStart, colEnd;
    int rowStart, rowEnd;

    initBoard();

    while (1) {
        printBoard();
        printf("Player %c's turn. Enter your move (e.g., A3 B4): ", currentPlayer);
        if (scanf(" %c%d %c%d", &colStart, &rowStart, &colEnd, &rowEnd) != 4) {
            printf("Invalid input. Exiting game.\n");
            break;
        }

        int startX, startY, endX, endY;
        getCoordinates(colStart, rowStart, &startX, &startY);
        getCoordinates(colEnd, rowEnd, &endX, &endY);

        performMove(startX, startY, endX, endY);
    }

    return 0;
}