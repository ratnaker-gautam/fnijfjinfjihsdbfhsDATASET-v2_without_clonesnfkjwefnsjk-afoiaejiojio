//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define PLAYER_ONE 'A' // Player 1's pieces
#define PLAYER_TWO 'B' // Player 2's pieces
#define EMPTY ' '

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((row < 3 && (row + col) % 2 == 1)) {
                board[row][col] = PLAYER_ONE; // Player 1's pieces
            } else if ((row > 4 && (row + col) % 2 == 1)) {
                board[row][col] = PLAYER_TWO; // Player 2's pieces
            } else {
                board[row][col] = EMPTY;
            }
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("    0   1   2   3   4   5   6   7\n");
    printf("  +---+---+---+---+---+---+---+---+\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d |", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf(" %c |", board[row][col]);
        }
        printf("\n  +---+---+---+---+---+---+---+---+\n");
    }
}

int isValidMove(int startRow, int startCol, int endRow, int endCol, char board[BOARD_SIZE][BOARD_SIZE], char player) {
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) return 0; // Out of bounds
    if (board[endRow][endCol] != EMPTY) return 0; // Not empty
    if (abs(startRow - endRow) == 1 && abs(startCol - endCol) == 1) return 1; // Normal move
    if (abs(startRow - endRow) == 2 && abs(startCol - endCol) == 2) {
        int midRow = (startRow + endRow) / 2;
        int midCol = (startCol + endCol) / 2;
        return (board[midRow][midCol] != EMPTY && board[midRow][midCol] != player); // Jumping over opponent
    }
    return 0; // Invalid move
}

void movePiece(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = EMPTY;

    // Check for jump
    if (abs(startRow - endRow) == 2) {
        int midRow = (startRow + endRow) / 2;
        int midCol = (startCol + endCol) / 2;
        board[midRow][midCol] = EMPTY; // Remove the jumped piece
    }
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);

    char currentPlayer = PLAYER_ONE; // Let's start with our brave Player 1
    printf("Welcome to the Quirky Checkers Game!\n");
    
    while (1) {
        printBoard(board);
        
        printf("Now it’s %c’s turn! (Enter startRow startCol endRow endCol): ", currentPlayer);
        
        int startRow, startCol, endRow, endCol;
        if (scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol) != 4) {
            printf("Hmm, looks like you tried to confuse me! Please try again.\n");
            while (getchar() != '\n'); // Clear invalid input
            continue;
        }
        
        if (!isValidMove(startRow, startCol, endRow, endCol, board, currentPlayer)) {
            printf("Invalid move! You know better than that, right?\n");
            continue;
        }
        
        movePiece(board, startRow, startCol, endRow, endCol);
        currentPlayer = (currentPlayer == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE; // Switch player
    }

    return 0;
}