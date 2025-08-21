//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *cb) {
    // Initialize an empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            cb->board[i][j] = EMPTY;
        }
    }

    // Set up pieces for both players
    for (int i = 0; i < BOARD_SIZE; i++) {
        cb->board[1][i] = WHITE; // White pawns
        cb->board[6][i] = BLACK; // Black pawns
    }

    // Set up other pieces
    cb->board[0][0] = cb->board[0][7] = 'R'; // Rook
    cb->board[0][1] = cb->board[0][6] = 'N'; // Knight
    cb->board[0][2] = cb->board[0][5] = 'B'; // Bishop
    cb->board[0][3] = 'Q'; // Queen
    cb->board[0][4] = 'K'; // King

    cb->board[7][0] = cb->board[7][7] = 'r'; // Rook
    cb->board[7][1] = cb->board[7][6] = 'n'; // Knight
    cb->board[7][2] = cb->board[7][5] = 'b'; // Bishop
    cb->board[7][3] = 'q'; // Queen
    cb->board[7][4] = 'k'; // King
}

void printBoard(ChessBoard *cb) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int validMove(ChessBoard *cb, int fromRow, int fromCol, int toRow, int toCol) {
    // Basic validation: Move should be within bounds and not to a spot occupied by own piece
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0;
    }
    if ((cb->board[fromRow][fromCol] == WHITE && cb->board[toRow][toCol] == WHITE) ||
        (cb->board[fromRow][fromCol] == BLACK && cb->board[toRow][toCol] == BLACK)) {
        return 0;
    }
    return 1;
}

void makeMove(ChessBoard *cb, int fromRow, int fromCol, int toRow, int toCol) {
    if (validMove(cb, fromRow, fromCol, toRow, toCol)) {
        cb->board[toRow][toCol] = cb->board[fromRow][fromCol];
        cb->board[fromRow][fromCol] = EMPTY;
    }
}

void aiMove(ChessBoard *cb) {
    int fromRow, fromCol, toRow, toCol;
    srand(time(0)); // Seed random number generator

    // Make random valid move
    while (1) {
        fromRow = rand() % BOARD_SIZE;
        fromCol = rand() % BOARD_SIZE;
        toRow = rand() % BOARD_SIZE;
        toCol = rand() % BOARD_SIZE;

        if (cb->board[fromRow][fromCol] == BLACK) {
            if (validMove(cb, fromRow, fromCol, toRow, toCol)) {
                makeMove(cb, fromRow, fromCol, toRow, toCol);
                break;
            }
        }
    }
}

int main() {
    ChessBoard cb;
    initializeBoard(&cb);
    printBoard(&cb);

    // Simple game loop
    for (int turn = 0; turn < 10; turn++) { // Limited to 10 turns for brevity
        if (turn % 2 == 0) {
            // White's turn (not implemented)
            printf("White's turn (not implemented).\n");
        } else {
            // Black's turn - AI Move
            printf("AI (Black) is making a move...\n");
            aiMove(&cb);
        }
        printBoard(&cb);
    }
    
    return 0;
}