//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    bool isWhiteTurn;
} GameState;

// Initialize chess board
void initBoard(GameState *game) {
    const char *initial_position[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(game->board[i], initial_position[i], BOARD_SIZE);
    }
    game->isWhiteTurn = true;
}

// Print the chess board
void printBoard(GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

// Check if the move is valid
bool isValidMove(char piece, int fromRow, int fromCol, int toRow, int toCol, GameState *game) {
    // Basic validity checks
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) 
        return false;
    
    char destination = game->board[toRow][toCol];

    if ((piece >= 'A' && piece <= 'Z' && game->isWhiteTurn) || 
        (piece >= 'a' && piece <= 'z' && !game->isWhiteTurn)) {
        return false; // Wrong turn
    }
    
    // Basic pieces validation (ignoring advanced rules)
    if (piece == 'P' || piece == 'p') { // Pawn
        int direction = (piece == 'P') ? -1 : 1;
        if (fromCol == toCol && 
            ((toRow - fromRow == direction && destination == '.') || 
            (toRow - fromRow == 2 * direction && fromRow == (piece == 'P' ? 6 : 1) && destination == '.'))) {
            return true;
        }
        // Attack position
        if (abs(fromCol - toCol) == 1 && toRow - fromRow == direction && destination != '.') {
            return true;
        }
    }
    //... add additional piece movements later for complete functionality
    
    return false; // Default to false for any other situations
}

// Make a move
void makeMove(int fromRow, int fromCol, int toRow, int toCol, GameState *game) {
    char movedPiece = game->board[fromRow][fromCol];
    game->board[toRow][toCol] = movedPiece;
    game->board[fromRow][fromCol] = '.';
    game->isWhiteTurn = !game->isWhiteTurn;
}

// Main game loop
void gameLoop() {
    GameState game;
    initBoard(&game);
    char input[5];

    while (true) {
        printBoard(&game);
        printf("%s's turn. Please enter your move (e.g., e2 e4): ", game.isWhiteTurn ? "White" : "Black");
        fgets(input, sizeof(input), stdin);
        
        if (strlen(input) < 5) {
            printf("Invalid input length.\n");
            continue; // Simple paranoia check to avoid mishaps
        }

        int fromCol = input[0] - 'a';
        int fromRow = 8 - (input[1] - '0');
        int toCol = input[3] - 'a';
        int toRow = 8 - (input[4] - '0');

        if (isValidMove(game.board[fromRow][fromCol], fromRow, fromCol, toRow, toCol, &game)) {
            makeMove(fromRow, fromCol, toRow, toCol, &game);
        } else {
            printf("Invalid move!\n");
        }
    }
}

int main() {
    gameLoop();
    return 0;
}