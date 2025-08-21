//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, WHITE_PAWN, BLACK_PAWN, WHITE_KING, BLACK_KING } Piece;
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard* cb) {
    memset(cb->board, EMPTY, sizeof(cb->board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        cb->board[1][i] = WHITE_PAWN;
        cb->board[6][i] = BLACK_PAWN;
    }
    cb->board[0][4] = WHITE_KING;
    cb->board[7][4] = BLACK_KING;
}

void printBoard(ChessBoard* cb) {
    printf("\n");
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            switch (cb->board[r][c]) {
                case WHITE_PAWN: printf("P "); break;
                case BLACK_PAWN: printf("p "); break;
                case WHITE_KING: printf("K "); break;
                case BLACK_KING: printf("k "); break;
                case EMPTY: printf(". "); break;
            }
        }
        printf("\n");
    }
}

bool isValidMove(ChessBoard* cb, int fromRow, int fromCol, int toRow, int toCol, Piece player) {
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) return false;
    if (cb->board[toRow][toCol] != EMPTY && (cb->board[toRow][toCol] % 2 == player % 2)) return false;

    // Pawns movement: No captures implemented
    if (player == WHITE_PAWN) {
        if (fromRow == 1 && toRow == 3 && fromCol == toCol && cb->board[2][toCol] == EMPTY) return true; // double move
        if (toRow == fromRow + 1 && fromCol == toCol) return true; // single move
    } else if (player == BLACK_PAWN) {
        if (fromRow == 6 && toRow == 4 && fromCol == toCol && cb->board[5][toCol] == EMPTY) return true; // double move
        if (toRow == fromRow - 1 && fromCol == toCol) return true; // single move
    }

    return false;
}

void makeMove(ChessBoard* cb, int fromRow, int fromCol, int toRow, int toCol) {
    cb->board[toRow][toCol] = cb->board[fromRow][fromCol];
    cb->board[fromRow][fromCol] = EMPTY;
}

int basicAI(ChessBoard* cb) {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (cb->board[r][c] == BLACK_PAWN) {
                if (isValidMove(cb, r, c, r - 1, c, BLACK_PAWN)) {
                    return (r << 8) + c; // return fromRow << 8 | fromCol
                }
            }
        }
    }
    return -1;
}

void playerMove(ChessBoard* cb) {
    int fromRow, fromCol, toRow, toCol;
    printf("Enter your move (row1 col1 row2 col2): ");
    scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);
    if (isValidMove(cb, fromRow, fromCol, toRow, toCol, WHITE_PAWN)) {
        makeMove(cb, fromRow, fromCol, toRow, toCol);
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessBoard board;
    initializeBoard(&board);

    while (true) {
        printBoard(&board);
        playerMove(&board);

        int aiMove = basicAI(&board);
        if (aiMove != -1) {
            int fromRow = aiMove >> 8;
            int fromCol = aiMove & 0xFF;
            makeMove(&board, fromRow, fromCol, fromRow - 1, fromCol);
        }
    }
    return 0;
}