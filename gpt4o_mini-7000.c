//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

// Function prototypes
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol, char player);
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol);
int isGameOver(char board[BOARD_SIZE][BOARD_SIZE], char player);
void playCheckers();

int main() {
    playCheckers();
    return 0;
}

// Function to initialize the checkers board
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = PLAYER1;
                } else if (i > 4) {
                    board[i][j] = PLAYER2;
                } else {
                    board[i][j] = EMPTY;
                }
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

// Function to print the current state of the board
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol, char player) {
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0;  // Out of bounds
    }
    if (board[fromRow][fromCol] != player) {
        return 0;  // Not player's piece
    }
    // Validate the move direction and distance
    if (player == PLAYER1) {
        if (toRow - fromRow != 1 || abs(toCol - fromCol) != 1) {
            return 0; // Not a valid move for Player 1
        }
    } else {
        if (fromRow - toRow != 1 || abs(toCol - fromCol) != 1) {
            return 0; // Not a valid move for Player 2
        }
    }
    if (board[toRow][toCol] != EMPTY) {
        return 0; // Target square not empty
    }
    return 1; // Valid move
}

// Function to execute the move on the board
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = EMPTY;
}

// Function to check for game over condition
int isGameOver(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player) {
                // Check all possible moves
                if (isMoveValid(board, i, j, i + 1, j + 1, player) ||
                    isMoveValid(board, i, j, i + 1, j - 1, player) ||
                    isMoveValid(board, i, j, i - 1, j + 1, player) ||
                    isMoveValid(board, i, j, i - 1, j - 1, player)) {
                    return 0; // There are still valid moves
                }
            }
        }
    }
    return 1; // No valid moves, game over
}

// Main function to play the checkers game
void playCheckers() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = PLAYER1;
    int fromRow, fromCol, toRow, toCol;
    initializeBoard(board);

    while (1) {
        printBoard(board);
        printf("Player %c, enter your move (e.g., 1A 2B): ", currentPlayer);
        char from[3], to[3];
        scanf("%s %s", from, to);

        fromRow = from[0] - '1'; // Convert '1'-'8' to 0-7
        fromCol = from[1] - 'A'; // Convert 'A'-'H' to 0-7
        toRow = to[0] - '1';     // Convert '1'-'8' to 0-7
        toCol = to[1] - 'A';     // Convert 'A'-'H' to 0-7

        if (isMoveValid(board, fromRow, fromCol, toRow, toCol, currentPlayer)) {
            makeMove(board, fromRow, fromCol, toRow, toCol);
            // Check for game over
            if (isGameOver(board, currentPlayer)) {
                printf("Player %c wins!\n", (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1);
                break;
            }
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch players
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}