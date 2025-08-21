//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    const char initialBoard[BOARD_SIZE][BOARD_SIZE] = {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };
    memcpy(board, initialBoard, sizeof(initialBoard));
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], const char* move, char player) {
    // This is where you can add specific move validation. 
    // For now, we just return 1 to simulate every move as valid.
    return 1;
}

void makeMove(char board[BOARD_SIZE][BOARD_SIZE], const char* move, char player) {
    int fromX = 8 - (move[1] - '0'); // Row input
    int fromY = move[0] - 'a';       // Column input
    int toX = 8 - (move[4] - '0');   // Target Row
    int toY = move[3] - 'a';         // Target Column
    
    // Move the piece on the board
    board[toX][toY] = board[fromX][fromY];
    board[fromX][fromY] = ' ';
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char move[6]; // Format: "e2 e4"
    
    initializeBoard(board);
    printf("Welcome to the Simple Chess Engine! Let's get ready to play!\n");

    char currentPlayer = 'W'; // 'W' for White, 'B' for Black
    while (1) {
        printBoard(board);
        printf("%s's turn. Enter your move (e.g, e2 e4): ", (currentPlayer == 'W') ? "White" : "Black");
        fgets(move, sizeof(move), stdin);
        
        // Remove the newline character
        move[strcspn(move, "\n")] = '\0';
        
        if (isMoveValid(board, move, currentPlayer)) {
            makeMove(board, move, currentPlayer);
            // Swap players
            currentPlayer = (currentPlayer == 'W') ? 'B' : 'W';
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}