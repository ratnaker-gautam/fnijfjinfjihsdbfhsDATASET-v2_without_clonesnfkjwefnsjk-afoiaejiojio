//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char *setup[SIZE] = {
        "rnbqkbnr", // Black pieces
        "pppppppp", // Black pawns
        "        ", // Empty
        "        ", // Empty
        "        ", // Empty
        "        ", // Empty
        "PPPPPPPP", // White pawns
        "RNBQKBNR"  // White pieces
    };
    for (int i = 0; i < SIZE; i++) {
        strncpy(chessBoard->board[i], setup[i], SIZE);
    }
}

void printBoard(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", chessBoard->board[i][j] == ' ' ? '.' : chessBoard->board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n");
}

int isValidMove(const char *move) {
    // Logic to validate a move string (e.g., "e2 e4")
    return strlen(move) == 5 && move[2] == ' ' &&
           move[0] >= 'a' && move[0] <= 'h' &&
           move[1] >= '1' && move[1] <= '8' &&
           move[3] >= 'a' && move[3] <= 'h' &&
           move[4] >= '1' && move[4] <= '8';
}

void makeMove(ChessBoard *chessBoard, const char *move) {
    int srcX = SIZE - (move[1] - '0') - 1;
    int srcY = move[0] - 'a';
    int destX = SIZE - (move[4] - '0') - 1;
    int destY = move[3] - 'a';

    // Move the piece
    chessBoard->board[destX][destY] = chessBoard->board[srcX][srcY];
    chessBoard->board[srcX][srcY] = ' '; // Empty the original position
}

int main() {
    ChessBoard chessBoard;
    char move[6];

    initializeBoard(&chessBoard);
    
    printf("Welcome to the Simple C Chess Engine!\n\n");
    
    while (1) {
        printBoard(&chessBoard);
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);
        
        move[strcspn(move, "\n")] = 0; // Remove newline

        if (strcmp(move, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        }

        if (isValidMove(move)) {
            makeMove(&chessBoard, move);
        } else {
            printf("Invalid move format. Please try again.\n");
        }
    }

    return 0;
}