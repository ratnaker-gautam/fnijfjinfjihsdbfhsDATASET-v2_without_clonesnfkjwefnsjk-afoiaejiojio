//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *cb) {
    // Initialize pieces with appreciation for the game
    const Piece initialSetup[BOARD_SIZE][BOARD_SIZE] = {
        { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK },
        { PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN },
        { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK },
    };

    memcpy(cb->board, initialSetup, sizeof(initialSetup));
}

void printBoard(const ChessBoard *cb) {
    // Gratefully displaying the chess board
    printf("  a b c d e f g h\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            switch (cb->board[row][col]) {
                case ROOK:   printf("R "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case QUEEN:  printf("Q "); break;
                case KING:   printf("K "); break;
                case PAWN:   printf("P "); break;
                case EMPTY:  printf(". "); break;
            }
        }
        printf("%d\n", 8 - row);
    }
    printf("  a b c d e f g h\n");
}

int isMoveValid(const ChessBoard *cb, const char *move) {
    // Simple move validation placeholder
    return 1; // Assume all moves are valid for demo purposes
}

void makeMove(ChessBoard *cb, const char *move) {
    // Execute the move (really basic logic)
    int fromRow = 8 - (move[1] - '0');
    int fromCol = move[0] - 'a';
    int toRow = 8 - (move[3] - '0');
    int toCol = move[2] - 'a';

    if (isMoveValid(cb, move)) {
        cb->board[toRow][toCol] = cb->board[fromRow][fromCol];
        cb->board[fromRow][fromCol] = EMPTY;
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);

    char move[5];
    while (1) {
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        
        // Parsing the input
        move[2] = ' '; // Replacing the space for condition check
        if (strcmp(move, "exit\n") == 0) {
            printf("Thank you for playing!\n");
            break;
        }
        
        makeMove(&chessBoard, move);
        printBoard(&chessBoard);
    }

    return 0;
}