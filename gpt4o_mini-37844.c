//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY '.'

char board[SIZE][SIZE];

// Function to initialize the checkers board
void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) { // Dark squares
                if (i < 3) {
                    board[i][j] = PLAYER1; // Player 1's pieces
                } else if (i > 4) {
                    board[i][j] = PLAYER2; // Player 2's pieces
                } else {
                    board[i][j] = EMPTY; // Empty squares
                }
            } else {
                board[i][j] = EMPTY; // Light squares
            }
        }
    }
}

// Function to print the board
void printBoard() {
    printf("\n  A B C D E F G H\n");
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
        return 0; // Out of bounds
    }
    if (board[endX][endY] != EMPTY) {
        return 0; // Target square is not empty
    }

    char piece = board[startX][startY];
    int direction = (piece == PLAYER1) ? 1 : -1; // Movement direction

    if (startX + direction == endX && (startY + 1 == endY || startY - 1 == endY)) {
        return 1; // Regular move
    }

    // Check for captures
    if (startX + 2 * direction == endX && (startY + 2 == endY || startY - 2 == endY)) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        if (board[middleX][middleY] != EMPTY && board[middleX][middleY] != piece) {
            return 1; // Valid capture move
        }
    }

    return 0; // Invalid move
}

// Function to make a move
void makeMove(int startX, int startY, int endX, int endY) {
    char piece = board[startX][startY];
    board[endX][endY] = piece;
    board[startX][startY] = EMPTY;

    // Check for capture
    if (abs(startX - endX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        board[middleX][middleY] = EMPTY;
    }
}

// Function to check if the game is over
int isGameOver() {
    int player1Count = 0, player2Count = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) player1Count++;
            if (board[i][j] == PLAYER2) player2Count++;
        }
    }

    return player1Count == 0 || player2Count == 0;
}

// Main function
int main() {
    initBoard();
    int startX, startY, endX, endY;
    char startCol, endCol;

    while (!isGameOver()) {
        printBoard();
        printf("Enter move (e.g., A1 B2): ");
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);

        startY = startCol - 'A';
        endY = endCol - 'A';
        startX -= 1; 
        endX -= 1;

        if (isValidMove(startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Game over!\n");
    return 0;
}