//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Piece representations
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

// The chessboard structure
char board[BOARD_SIZE][BOARD_SIZE] = {
    {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
};

// Function prototypes
void printBoard();
int evaluateBoard();
void aiMove();
int isValidMove(int fromRow, int fromCol, int toRow, int toCol);
void playerMove();

int main() {
    printf("Welcome to Chess AI! Let's start the game.\n");
    printBoard();

    while (1) {
        playerMove(); // Player's turn
        printBoard();
        aiMove(); // AI's turn
        printBoard();
    }
    return 0;
}

// Function to print the current state of the board
void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", BOARD_SIZE - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }
}

// Simple evaluation of the board for the AI (just counts material)
int evaluateBoard() {
    int score = 0;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == PAWN) score += 1;
            if (board[row][col] == ROOK) score += 5;
            if (board[row][col] == KNIGHT) score += 3;
            if (board[row][col] == BISHOP) score += 3;
            if (board[row][col] == QUEEN) score += 9;
            if (board[row][col] == KING) score += 0; // Don't count the King as it cannot be captured
            // Subtract for opponent pieces
            if (board[row][col] >= 'a' && board[row][col] <= 'z') {
                score -= (board[row][col] - 'a' + 1); // Lowercase for black
            }
        }
    }
    return score;
}

// Placeholder for AI move logic (random move for a start)
void aiMove() {
    printf("AI is making its move...\n");
    // A simple random move logic (replace with better AI logic)
    int fromRow, fromCol, toRow, toCol;

    while (1) {
        fromRow = rand() % BOARD_SIZE;
        fromCol = rand() % BOARD_SIZE;
        toRow = rand() % BOARD_SIZE;
        toCol = rand() % BOARD_SIZE;

        if (isValidMove(fromRow, fromCol, toRow, toCol)) {
            board[toRow][toCol] = board[fromRow][fromCol];
            board[fromRow][fromCol] = EMPTY;
            break;
        }
    }
}

// Check if the move is valid (Basic rules)
int isValidMove(int fromRow, int fromCol, int toRow, int toCol) {
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0; // Move out of bounds
    }
    if (board[fromRow][fromCol] == EMPTY) {
        return 0; // No piece to move
    }
    return 1; // Default to valid; you may expand rules here
}

// Function to handle player input and move
void playerMove() {
    printf("Your turn! Enter your move (e.g., e2 e4): ");
    char move[8];
    fgets(move, sizeof(move), stdin);

    int fromRow = 8 - (move[1] - '0');
    int fromCol = move[0] - 'a';
    int toRow = 8 - (move[4] - '0');
    int toCol = move[3] - 'a';

    if (isValidMove(fromRow, fromCol, toRow, toCol)) {
        board[toRow][toCol] = board[fromRow][fromCol];
        board[fromRow][fromCol] = EMPTY;
    } else {
        printf("Invalid move. Try again.\n");
        playerMove(); // Retry if invalid
    }
}