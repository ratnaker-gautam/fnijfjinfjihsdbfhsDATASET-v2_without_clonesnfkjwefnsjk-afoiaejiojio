//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char *initial[] = {
        "rnbqkbnr",  // Black pieces
        "pppppppp",  // Black pawns
        "        ",  // Empty
        "        ",  // Empty
        "        ",  // Empty
        "        ",  // Empty
        "PPPPPPPP",  // White pawns
        "RNBQKBNR"   // White pieces
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(chessBoard->board[i], initial[i], BOARD_SIZE);
    }
}

void printBoard(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d|", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", chessBoard->board[row][col] == ' ' ? '.' : chessBoard->board[row][col]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int isValidMove(const ChessBoard *chessBoard, const char *move) {
    // Basic validation: Check format (e.g., e2 e4)
    if (strlen(move) != 5 || move[2] != ' ') return 0;

    // Check if the starting position and ending position are valid
    int startCol = move[0] - 'a';
    int startRow = 8 - (move[1] - '0');
    int endCol = move[3] - 'a';
    int endRow = 8 - (move[4] - '0');

    if (startCol < 0 || startCol >= BOARD_SIZE || startRow < 0 || startRow >= BOARD_SIZE ||
        endCol < 0 || endCol >= BOARD_SIZE || endRow < 0 || endRow >= BOARD_SIZE) {
        return 0;
    }
    return 1;
}

void makeMove(ChessBoard *chessBoard, const char *move) {
    int startCol = move[0] - 'a';
    int startRow = 8 - (move[1] - '0');
    int endCol = move[3] - 'a';
    int endRow = 8 - (move[4] - '0');

    // Move the piece
    chessBoard->board[endRow][endCol] = chessBoard->board[startRow][startCol];
    chessBoard->board[startRow][startCol] = ' ';
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);

    char move[6];
    int turn = 0; // 0 for White, 1 for Black

    while (1) {
        printBoard(&chessBoard);

        if (turn == 0) {
            printf("White's turn (e.g., e2 e4): ");
        } else {
            printf("Black's turn (e.g., e7 e5): ");
        }
        
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0;  // Remove newline character

        if (isValidMove(&chessBoard, move)) {
            makeMove(&chessBoard, move);
            turn = 1 - turn; // Switch turns
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }

    return 0;
}