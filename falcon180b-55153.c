//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
} Piece;

typedef struct {
    Piece pieces[64]; // 8x8 board
} Board;

void initBoard(Board *board) {
    for (int i = 0; i < 64; i++) {
        board->pieces[i].row = -1;
        board->pieces[i].col = -1;
    }
}

void printBoard(Board *board) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (board->pieces[row * 8 + col].row >= 0) {
                printf("%c", 'A' + board->pieces[row * 8 + col].row);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int isValidMove(Board *board, int row, int col) {
    Piece piece = board->pieces[row * 8 + col];
    if (piece.row == -1) {
        return 0;
    }
    int dx = (col - piece.col) / 8;
    int dy = (row - piece.row) / 8;
    if (dx == 0 && dy == 0) {
        return 0;
    }
    int nx = col + dx;
    int ny = row + dy;
    if (nx < 0 || ny < 0 || nx >= 8 || ny >= 8) {
        return 0;
    }
    Piece target = board->pieces[ny * 8 + nx];
    if (target.row == -1) {
        return 1;
    }
    return 0;
}

void movePiece(Board *board, int fromRow, int fromCol, int toRow, int toCol) {
    Piece from = board->pieces[fromRow * 8 + fromCol];
    Piece to = board->pieces[toRow * 8 + toCol];
    if (from.row == -1 || to.row == -1) {
        return;
    }
    board->pieces[toRow * 8 + toCol] = from;
    board->pieces[fromRow * 8 + fromCol] = to;
}

int main() {
    Board board;
    initBoard(&board);
    int row = 0;
    int col = 0;
    while (1) {
        printf("Enter row and column to move piece (e.g. A1): ");
        scanf("%d%d", &row, &col);
        if (isValidMove(&board, row, col)) {
            movePiece(&board, row, col, row, col);
        }
        printBoard(&board);
    }
    return 0;
}