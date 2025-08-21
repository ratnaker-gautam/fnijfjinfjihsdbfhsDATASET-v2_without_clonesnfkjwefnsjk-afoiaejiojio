//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Define the chess pieces
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

// Struct to represent the state of the chessboard
typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function to initialize the chessboard
void initializeBoard(ChessBoard *chessBoard) {
    const char *initialSetup[BOARD_SIZE] = {
        "RNBQKBNR",
        "PPPPPPPP",
        "        ",
        "        ",
        "        ",
        "        ",
        "pppppppp",
        "rnbqkbnr"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessBoard->board[i][j] = initialSetup[i][j];
        }
    }
}

// Function to print the chessboard
void printBoard(ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int isValidMove(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    // Check bounds
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }

    // For simplicity, only check for non-capture pawn moves
    char piece = chessBoard->board[startX][startY];
    if (piece == PAWN) {
        if (endX == startX - 1 && endY == startY && chessBoard->board[endX][endY] == EMPTY) {
            return 1; // Valid move
        }
    } else if (piece == 'p') {
        if (endX == startX + 1 && endY == startY && chessBoard->board[endX][endY] == EMPTY) {
            return 1; // Valid move
        }
    }
    return 0; // Invalid move
}

// Function to move a piece
void movePiece(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
    chessBoard->board[startX][startY] = EMPTY;
}

// Main game loop
int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    while (1) {
        printBoard(&chessBoard);

        char input[6];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        char start[2], end[2];
        sscanf(input, "%s %s", start, end);

        int startX = 8 - (start[1] - '0');
        int startY = start[0] - 'a';
        int endX = 8 - (end[1] - '0');
        int endY = end[0] - 'a';

        if (isValidMove(&chessBoard, startX, startY, endX, endY)) {
            movePiece(&chessBoard, startX, startY, endX, endY);
        } else {
            printf("Invalid move, please try again.\n");
        }
    }
    
    printf("Game exited.\n");
    return 0;
}