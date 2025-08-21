//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessGame;

void initializeBoard(ChessGame *game);
void printBoard(const ChessGame *game);
int movePiece(ChessGame *game, const char *move);
int isValidMove(const char *move);
int getPieceColor(char piece);
void cleanup();

int main() {
    ChessGame game;
    char move[6];
    int turn = 1; // 1 for white, -1 for black

    initializeBoard(&game);
    printBoard(&game);

    while (1) {
        printf("Player %s's turn. Enter your move (or 'exit' to quit): ", turn == 1 ? "White" : "Black");
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0;  // Remove newline character

        if (strcmp(move, "exit") == 0) {
            printf("Exiting the game.\n");
            break;
        }

        if (isValidMove(move) && movePiece(&game, move)) {
            printBoard(&game);
            turn *= -1; // Switch turn
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }

    cleanup();
    return 0;
}

void initializeBoard(ChessGame *game) {
    const char *initialLayout[] = {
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
        strcpy(game->board[i], initialLayout[i]);
    }
}

void printBoard(const ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j] == ' ' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(ChessGame *game, const char *move) {
    // Moves are expected in the format: e2e4, a7a8Q, etc.
    int fromCol = move[0] - 'a';
    int fromRow = SIZE - (move[1] - '0');
    int toCol = move[2] - 'a';
    int toRow = SIZE - (move[3] - '0');

    if (fromCol < 0 || fromCol >= SIZE || toCol < 0 || toCol >= SIZE || 
        fromRow < 0 || fromRow >= SIZE || toRow < 0 || toRow >= SIZE) {
        return 0; // Out of bounds
    }

    char piece = game->board[fromRow][fromCol];
    
    // Basic validation: Cannot move an empty square or own colored piece
    if (piece == ' ' || (getPieceColor(piece) == 1 && getPieceColor(game->board[toRow][toCol]) == 1) || 
        (getPieceColor(piece) == -1 && getPieceColor(game->board[toRow][toCol]) == -1)) {
        return 0;
    }

    game->board[toRow][toCol] = piece; // Move piece
    game->board[fromRow][fromCol] = ' '; // Empty the original square
    return 1;
}

int isValidMove(const char *move) {
    if (strlen(move) != 4) return 0; // Move should be exactly 4 characters
    if (move[0] < 'a' || move[0] > 'h') return 0; // Column a-h
    if (move[1] < '1' || move[1] > '8') return 0; // Row 1-8
    if (move[2] < 'a' || move[2] > 'h') return 0; // Column a-h
    if (move[3] < '1' || move[3] > '8') return 0; // Row 1-8
    return 1;
}

int getPieceColor(char piece) {
    if (piece >= 'A' && piece <= 'Z') {
        return 1; // White
    } else if (piece >= 'a' && piece <= 'z') {
        return -1; // Black
    }
    return 0; // Unoccupied
}

void cleanup() {
    // Placeholder for resource cleanup if necessary
}