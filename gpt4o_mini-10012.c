//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    char board[SIZE][SIZE];
    int turn;
} ChessGame;

void initializeBoard(ChessGame *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    
    const char *initial[SIZE] = {
        "rnbqkbnr", 
        "pppppppp", 
        "        ", 
        "        ", 
        "        ", 
        "        ", 
        "PPPPPPPP", 
        "RNBQKBNR"
    };

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = initial[i][j];
        }
    }
    
    game->turn = WHITE;
}

void printBoard(const ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            char piece = game->board[i][j];
            printf("%c ", piece == EMPTY ? '.' : piece);
        }
        printf("%d\n", i + 1);
    }
    printf("  a b c d e f g h\n");
}

bool isValidMove(int startX, int startY, int endX, int endY, const ChessGame *game) {
    // Basic rules for valid moves could be included here
    if (startX < 0 || startY < 0 || endX < 0 || endY < 0 || startX >= SIZE || startY >= SIZE || endX >= SIZE || endY >= SIZE) {
        return false; // Out of bounds
    }
    if (game->board[startX][startY] == EMPTY) {
        return false; // No piece in start position
    }
    // Additional rules can be added for specific piece movements
    return true;
}

void movePiece(int startX, int startY, int endX, int endY, ChessGame *game) {
    char piece = game->board[startX][startY];
    game->board[endX][endY] = piece;
    game->board[startX][startY] = EMPTY;
}

void switchTurn(ChessGame *game) {
    game->turn = (game->turn == WHITE) ? BLACK : WHITE;
}

void playGame() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);
    
    while (true) {
        char command[10];
        printf("Enter move (e.g., e2 e4): ");
        fgets(command, sizeof(command), stdin);
        
        int startX = command[1] - '1'; // Convert character '1' to 0
        int startY = command[0] - 'a'; // Convert 'a' to 0
        int endX = command[4] - '1'; 
        int endY = command[3] - 'a'; 
        
        if (isValidMove(startX, startY, endX, endY, &game)) {
            movePiece(startX, startY, endX, endY, &game);
            switchTurn(&game);
            printBoard(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Chess Game!\n");
    playGame();
    return 0;
}