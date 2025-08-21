//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'O'  // Player 1
#define PLAYER2 'X'  // Player 2

char board[SIZE][SIZE];
int playerTurn = 1;

// Function prototypes
void initializeBoard();
void printBoard();
int makeMove(int startX, int startY, int endX, int endY);
void playGame();
void recursiveGameLogic(int moveCount);

int main() {
    initializeBoard();
    playGame();
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) board[i][j] = PLAYER1; // Player1 pieces
                else if (i > 4) board[i][j] = PLAYER2; // Player2 pieces
                else board[i][j] = EMPTY;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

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

void switchPlayer() {
    playerTurn = (playerTurn == 1) ? 2 : 1;
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Check if move is within board limits and the start position has a player's piece
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE || board[endX][endY] != EMPTY) return 0;

    char playerPiece = (playerTurn == 1) ? PLAYER1 : PLAYER2;
    char opponentPiece = (playerTurn == 1) ? PLAYER2 : PLAYER1;

    if (board[startX][startY] != playerPiece) return 0;

    // Check if the move is a valid diagonal move
    if (abs(startX - endX) == 1 && abs(startY - endY) == 1) return 1; // Simple move

    // Check for jump move rules
    if (abs(startX - endX) == 2 && abs(startY - endY) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        if (board[middleX][middleY] == opponentPiece) return 1; // Jump over opponent's piece
    }
    return 0;
}

int makeMove(int startX, int startY, int endX, int endY) {
    if (!isValidMove(startX, startY, endX, endY)) {
        printf("Invalid move!\n");
        return 0;
    }

    board[endX][endY] = board[startX][startY]; // Move the piece
    board[startX][startY] = EMPTY; // Empty the start position

    // Check for potential captures
    if (abs(startX - endX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        board[middleX][middleY] = EMPTY; // Capture opponent piece
    }
    return 1;
}

void playGame() {
    int startX, startY, endX, endY;
    
    while (1) {
        printBoard();
        printf("Player %d's turn. Enter your move (e.g., 'B3 C4'): ", playerTurn);
        char input[10];
        fgets(input, sizeof(input), stdin);
        
        // Parse user input
        startY = input[0] - 'A'; // Column
        startX = input[1] - '1'; // Row
        endY = input[3] - 'A'; // Column
        endX = input[4] - '1'; // Row
        
        if (makeMove(startX, startY, endX, endY)) {
            switchPlayer(); // Switch the turn after a successful move
        }
    }
}