//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Constants for the game
#define SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
bool makeMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player);
bool isMoveValid(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player);
bool isInBounds(int row, int col);
void freeMoveInput(char *input);
void playGame();

int main() {
    printf("Welcome to the Exciting C Chess Engine!\n");
    playGame();
    return 0;
}

void playGame() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    printBoard(board);

    char currentPlayer = WHITE;
    while (true) {
        char moveInput[10];
        printf("Player %c, enter your move (e.g., e2 e4): ", currentPlayer);
        fgets(moveInput, sizeof(moveInput), stdin);
        moveInput[strcspn(moveInput, "\n")] = 0; // Remove trailing newline

        int startRow = SIZE - (moveInput[1] - '0');
        int startCol = moveInput[0] - 'a';
        int endRow = SIZE - (moveInput[4] - '0');
        int endCol = moveInput[3] - 'a';

        if (makeMove(board, startRow, startCol, endRow, endCol, currentPlayer)) {
            printBoard(board);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
        } else {
            printf("Invalid move, try again!\n");
        }
    }
}

void initializeBoard(char board[SIZE][SIZE]) {
    // Set empty spaces
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Place pawns
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = WHITE; // White pawns
        board[6][i] = BLACK; // Black pawns
    }

    // Place rooks
    board[0][0] = board[0][7] = WHITE;
    board[7][0] = board[7][7] = BLACK;

    // Place knights
    board[0][1] = board[0][6] = WHITE;
    board[7][1] = board[7][6] = BLACK;

    // Place bishops
    board[0][2] = board[0][5] = WHITE;
    board[7][2] = board[7][5] = BLACK;

    // Place queens and kings
    board[0][3] = WHITE;
    board[0][4] = WHITE;
    board[7][3] = BLACK;
    board[7][4] = BLACK;
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool makeMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player) {
    if (!isMoveValid(board, startRow, startCol, endRow, endCol, player)) {
        return false;
    }

    // Move the piece
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = EMPTY;
    return true;
}

bool isMoveValid(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol, char player) {
    if (!isInBounds(startRow, startCol) || !isInBounds(endRow, endCol)) {
        return false; // Out of bounds
    }
    if (board[startRow][startCol] != player) {
        return false; // Wrong player's piece
    }
    if (board[endRow][endCol] != EMPTY && board[endRow][endCol] == player) {
        return false; // Cannot capture own piece
    }
    // Simplified move validation (additional rules can be added)
    return true; 
}

bool isInBounds(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}