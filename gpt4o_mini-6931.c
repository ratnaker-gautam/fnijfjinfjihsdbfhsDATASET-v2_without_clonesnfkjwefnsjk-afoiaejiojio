//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Function declarations
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
bool isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol, char player);
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol);
bool hasValidMoves(char board[BOARD_SIZE][BOARD_SIZE], char player);
bool isGameOver(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int startRow, startCol, endRow, endCol;
    char currentPlayer = 'X';

    initializeBoard(board);
    
    while (!isGameOver(board)) {
        printBoard(board);
        printf("Player %c, enter your move (startRow startCol endRow endCol): ", currentPlayer);
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (isMoveValid(board, startRow, startCol, endRow, endCol, currentPlayer)) {
            makeMove(board, startRow, startCol, endRow, endCol);
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X'; // Switch players
        } else {
            printf("Invalid Move! Please try again.\n");
        }
    }
    
    printf("Game Over! Player %c wins!\n", (currentPlayer == 'X') ? 'O' : 'X');
    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                board[i][j] = 'X'; // Player 1
            } else if ((i + j) % 2 != 0 && i > 4) {
                board[i][j] = 'O'; // Player 2
            } else {
                board[i][j] = '.'; // Empty space
            }
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol, char player) {
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return false; // Out-of-bounds
    }
    if (board[startRow][startCol] != player || board[endRow][endCol] != '.') {
        return false; // Invalid source or destination
    }
    // Normal move check
    if (endRow - startRow == (player == 'X' ? 1 : -1) && abs(endCol - startCol) == 1) {
        return true; // Valid move
    }
    // Capture move check
    if (endRow - startRow == (player == 'X' ? 2 : -2) && abs(endCol - startCol) == 2) {
        int middleRow = (startRow + endRow) / 2;
        int middleCol = (startCol + endCol) / 2;
        if (board[middleRow][middleCol] != player && board[middleRow][middleCol] != '.') {
            return true; // Valid capture
        }
    }
    return false;
}

void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol]; // Move piece
    board[startRow][startCol] = '.'; // Vacate the starting spot
    // Check for captures
    if (abs(endRow - startRow) == 2) {
        int middleRow = (startRow + endRow) / 2;
        int middleCol = (startCol + endCol) / 2;
        board[middleRow][middleCol] = '.'; // Remove captured piece
    }
}

bool hasValidMoves(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player) {
                // Check possible moves for this piece
                for (int newRow = i - 2; newRow <= i + 2; newRow++) {
                    for (int newCol = j - 2; newCol <= j + 2; newCol++) {
                        if (isMoveValid(board, i, j, newRow, newCol, player)) {
                            return true; // Valid move found
                        }
                    }
                }
            }
        }
    }
    return false; // No valid moves
}

bool isGameOver(char board[BOARD_SIZE][BOARD_SIZE]) {
    return !hasValidMoves(board, 'X') || !hasValidMoves(board, 'O');
}