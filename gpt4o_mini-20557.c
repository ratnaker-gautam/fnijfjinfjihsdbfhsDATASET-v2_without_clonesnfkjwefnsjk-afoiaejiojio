//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} PieceType;

typedef struct {
    PieceType type;
    int color; // 0 for white, 1 for black
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const PieceType initialPieces[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            chessBoard->board[i][j].type = EMPTY;
            chessBoard->board[i][j].color = -1; // no color yet
        }
    }

    // Place white pieces    
    for (int j = 0; j < BOARD_SIZE; ++j) {
        chessBoard->board[0][j].type = initialPieces[j];
        chessBoard->board[0][j].color = 0; // white color
        chessBoard->board[1][j].type = PAWN;
        chessBoard->board[1][j].color = 0; // white color
    }

    // Place black pieces
    for (int j = 0; j < BOARD_SIZE; ++j) {
        chessBoard->board[7][j].type = initialPieces[j];
        chessBoard->board[7][j].color = 1; // black color
        chessBoard->board[6][j].type = PAWN;
        chessBoard->board[6][j].color = 1; // black color
    }
}

void printBoard(const ChessBoard *chessBoard) {
    const char *pieceSymbols[] = {".", "P", "N", "B", "R", "Q", "K"};
    for (int i = BOARD_SIZE - 1; i >= 0; --i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (chessBoard->board[i][j].type == EMPTY) {
                printf("%s ", pieceSymbols[0]);
            } else {
                printf("%s ", pieceSymbols[chessBoard->board[i][j].type + 1]);
            }
        }
        printf("\n");
    }
}

void makeMove(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    // Checking and moving the piece (to keep it simple, no full chess rules implemented)
    if (chessBoard->board[startX][startY].type != EMPTY) {
        chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
        chessBoard->board[startX][startY].type = EMPTY;
        chessBoard->board[startX][startY].color = -1; // Reset color
    } else {
        printf("No piece at starting position!\n");
    }
}

char *getInput() {
    char *input = malloc(100);
    printf("Enter your move (e.g. e2 e4): ");
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
    return input;
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);

    while (1) {
        char *input = getInput();
        int startX, startY, endX, endY;
        // Let’s surprise ourselves by parsing the input unexpectedly
        if (sscanf(input, "%c%d %c%d", 
                   &startX, &startY, 
                   &endX, &endY) != 4) {
            printf("Invalid input format! Use: e2 e4\n");
            free(input);
            continue;
        }
        // Remap letters (columns) to numbers for array indexing
        startX = BOARD_SIZE - (startY - '0');
        startY = startX + (startX % 2 == 0 ? 0 : 1);
        endX = BOARD_SIZE - (endY - '0');
        endY = endX + (startY % 2 == 0 ? 0 : 1);

        makeMove(&chessBoard, startX, startY, endX, endY);
        printBoard(&chessBoard);
        free(input);
    }

    return 0;
}