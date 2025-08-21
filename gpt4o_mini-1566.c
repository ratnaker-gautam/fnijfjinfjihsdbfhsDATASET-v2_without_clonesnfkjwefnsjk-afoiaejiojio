//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

char board[SIZE][SIZE];

// Function to initialize the board
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'B'; // Black pieces
            } else if (i > 4) {
                board[i][j] = 'R'; // Red pieces
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

// Function to print the game board
void printBoard() {
    printf("   A B C D E F G H\n");
    printf("   -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf("   -----------------\n");
}

// Function to convert column letter to index
int letterToIndex(char letter) {
    return letter - 'A';
}

// Function to check if the move is valid
bool isValidMove(int startX, int startY, int endX, int endY, char player) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return false; // Out of bounds
    }
    if (board[endX][endY] != ' ') {
        return false; // Target square not empty
    }
    int direction = (player == 'R') ? -1 : 1; // Move direction based on player
    if (endX - startX != direction) {
        return false; // Must move forward
    }
    if (abs(endY - startY) != 1) {
        return false; // Must move diagonally
    }
    return true;
}

// Function to make a move
void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = ' ';
}

// Function to get user input
void getUserInput(char player) {
    char startCol, endCol;
    int startRow, endRow;
    printf("Player %c, enter your move (e.g., B3 C4): ", player);
    scanf(" %c%d %c%d", &startCol, &startRow, &endCol, &endRow);

    int startX = SIZE - startRow;
    int startY = letterToIndex(startCol);
    int endX = SIZE - endRow;
    int endY = letterToIndex(endCol);

    if (isValidMove(startX, startY, endX, endY, player)) {
        makeMove(startX, startY, endX, endY);
    } else {
        printf("Invalid move, try again.\n");
        getUserInput(player);
    }
}

// Main game loop
int main() {
    initializeBoard();
    printBoard();
    char currentPlayer = 'R';
    
    while (true) {
        getUserInput(currentPlayer);
        printBoard();
        
        // Switch player
        if (currentPlayer == 'R') {
            currentPlayer = 'B';
        } else {
            currentPlayer = 'R';
        }
    }
    
    return 0;
}