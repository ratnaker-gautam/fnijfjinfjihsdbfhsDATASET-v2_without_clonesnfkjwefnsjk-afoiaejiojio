//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// Define a structure for the game board
struct GameBoard {
    int cells[8][8];
};

// Function to initialize the game board
void initializeGameBoard(struct GameBoard* board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->cells[i][j] = 0;
        }
    }
}

// Function to check if a cell on the board is valid for a move
int isValidMove(struct GameBoard* board, int row, int col) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (board->cells[row][i] && board->cells[col][j]) {
                return 0; // Not a valid move
            }
        }
    }
    return 1; // Valid move
}

// Function to move a piece from one cell to another on the board
void movePiece(struct GameBoard* board, int row, int col, int newRow, int newCol) {
    if (isValidMove(board, row, col)) {
        board->cells[newRow][newCol] = board->cells[row][col];
        board->cells[row][col] = 0;
    }
}

// Function to print the current state of the board
void printBoard(struct GameBoard* board) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            printf("%d ", board->cells[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to play the game
void playGame(struct GameBoard* board) {
    int row, col, newRow, newCol;
    printf("Player 1: Choose a cell to move your piece to:\n");
    scanf("%d %d", &row, &col);
    printf("Player 2: Choose a cell to move your piece to:\n");
    scanf("%d %d", &newRow, &newCol);
    movePiece(board, row, col, newRow, newCol);
    printBoard(board);
}

// Function to check if the game is over
int isGameOver(struct GameBoard* board) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (board->cells[i][j]!= 0) {
                return 0; // Game is not over
            }
        }
    }
    return 1; // Game is over
}

// Main function to set up the game board, print the initial state, and start the game
int main() {
    struct GameBoard gameBoard;
    initializeGameBoard(&gameBoard);
    printBoard(&gameBoard);
    while (!isGameOver(&gameBoard)) {
        playGame(&gameBoard);
    }
    return 0;
}