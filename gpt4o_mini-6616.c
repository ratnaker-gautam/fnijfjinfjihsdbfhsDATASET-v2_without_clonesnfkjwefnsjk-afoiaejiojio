//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1

typedef struct {
    char piece;
    int color; // 0: white, 1: black
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    // Initialize pieces for both players
    const char *pieces = "rnbqkp";
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessBoard->board[i][j].piece = ' ';
            chessBoard->board[i][j].color = -1;
        }
    }

    // Place Black pieces
    for (int i = 0; i < 6; i++) {
        chessBoard->board[0][i].piece = pieces[i];
        chessBoard->board[0][i].color = BLACK;
        chessBoard->board[1][i].piece = 'p';
        chessBoard->board[1][i].color = BLACK;
    }

    // Place White pieces
    for (int i = 0; i < 6; i++) {
        chessBoard->board[7][i].piece = pieces[i] - 32; // ASCII for uppercase
        chessBoard->board[6][i].piece = 'P';
        chessBoard->board[6][i].color = WHITE;
    }
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d | ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j].piece);
        }
        printf("|\n");
    }
    printf("    a b c d e f g h\n");
}

int movePiece(ChessBoard *chessBoard, const char *move) {
    int fromRow = move[1] - '1';
    int fromCol = move[0] - 'a';
    int toRow = move[3] - '1';
    int toCol = move[2] - 'a';

    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE)
        return 0; // Invalid move

    Square *fromSquare = &chessBoard->board[fromRow][fromCol];
    Square *toSquare = &chessBoard->board[toRow][toCol];

    // Basic move validation
    if (fromSquare->piece == ' ' || (toSquare->color == fromSquare->color)) {
        return 0; // Cannot move
    }

    // Move piece
    toSquare->piece = fromSquare->piece;
    toSquare->color = fromSquare->color;
    fromSquare->piece = ' ';
    fromSquare->color = -1;
    return 1;
}

int main() {
    ChessBoard chessBoard;
    char move[5];

    initializeBoard(&chessBoard);
    printBoard(&chessBoard);

    while (1) {
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);

        if (strncmp(move, "exit", 4) == 0) {
            break;
        }
        move[2] = 32; // Replace space between move
        if (!movePiece(&chessBoard, move)) {
            printf("Invalid move, please try again.\n");
        } else {
            printBoard(&chessBoard);
        }
    }

    return 0;
}