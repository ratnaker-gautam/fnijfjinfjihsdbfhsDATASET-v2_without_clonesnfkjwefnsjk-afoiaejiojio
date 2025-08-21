//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard) {
    // Place pieces on the board
    const char *initial[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "--------",
        "--------",
        "--------",
        "--------",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < SIZE; ++i) {
        strncpy(chessboard->board[i], initial[i], SIZE);
    }
}

void printBoard(const ChessBoard *chessboard) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; ++i) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", chessboard->board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(ChessBoard *chessboard, const char *move) {
    int fromCol = move[0] - 'a'; // Column a-h
    int fromRow = SIZE - (move[1] - '0'); // Row 8-1
    int toCol = move[2] - 'a';
    int toRow = SIZE - (move[3] - '0');
    
    if (fromCol < 0 || fromCol >= SIZE || fromRow < 0 || fromRow >= SIZE ||
        toCol < 0 || toCol >= SIZE || toRow < 0 || toRow >= SIZE) {
        printf("Invalid move. Please enter again in format: e2e4\n");
        return -1; // Invalid move
    }

    // Basic rule: you cannot move to the same square
    if (fromRow == toRow && fromCol == toCol) {
        printf("Cannot move to the same square.\n");
        return -1;
    }

    // Move piece
    chessboard->board[toRow][toCol] = chessboard->board[fromRow][fromCol];
    chessboard->board[fromRow][fromCol] = '-'; // Empty the original spot
    return 0; // Move successful
}

int main() {
    ChessBoard chessboard;
    char move[5]; // Buffer to hold the move string (like 'e2e4')

    initializeBoard(&chessboard);
    
    while (1) {
        printBoard(&chessboard);
        printf("Enter your move (e.g., e2e4), or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);
        
        // Remove newline character
        move[strcspn(move, "\n")] = 0;

        if (strcmp(move, "exit") == 0) {
            break; // Exit the game loop
        }
        
        if (movePiece(&chessboard, move) == -1) {
            continue; // Invalid move, prompt again
        }
    }

    printf("Exiting the chess game.\n");
    return 0;
}