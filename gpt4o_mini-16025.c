//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Function to print the chess board
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to initialize the chessboard
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    const char* initialSetup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(board[i], initialSetup[i], BOARD_SIZE);
    }
}

// Check if the move is valid (basic implementation)
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], char piece, int startRow, int startCol, int endRow, int endCol) {
    // Add basic validation logic (this is very simplified)
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (board[endRow][endCol] == ' ' || board[endRow][endCol] != piece) {
        return 1; // Valid move (to empty square or capturing an enemy piece)
    }
    return 0; // Invalid move
}

// Move a piece on the chessboard
void movePiece(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = ' ';
}

// Function to convert input from algebraic notation to indices
void convertMove(char* move, int* startRow, int* startCol, int* endRow, int* endCol) {
    // Example move format: e2 e4
    *startCol = move[0] - 'a';
    *startRow = 8 - (move[1] - '0');
    *endCol = move[3] - 'a';
    *endRow = 8 - (move[4] - '0');
}

// Main game loop
void playGame() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = 'W';
    char playerSymbol;
    char move[6];
    int startRow, startCol, endRow, endCol;

    initializeBoard(board);
    
    while (1) {
        printBoard(board);

        playerSymbol = (currentPlayer == 'W') ? 'P' : 'p'; // White plays uppercase, Black lowercase
        printf("Player %c, enter your move (e.g. e2 e4): ", currentPlayer);
        fgets(move, sizeof(move), stdin);
        
        convertMove(move, &startRow, &startCol, &endRow, &endCol);
        if (isValidMove(board, playerSymbol, startRow, startCol, endRow, endCol)) {
            movePiece(board, startRow, startCol, endRow, endCol);
            currentPlayer = (currentPlayer == 'W') ? 'B' : 'W'; // Switch player
        } else {
            printf("Oops! Invalid move. Try again.\n");
        }
    }
}

int main() {
    printf("🎉 Welcome to the Cheery Chess Game! 🎉\n");
    printf("Let's make some delightful moves!\n");
    playGame();
    return 0;
}