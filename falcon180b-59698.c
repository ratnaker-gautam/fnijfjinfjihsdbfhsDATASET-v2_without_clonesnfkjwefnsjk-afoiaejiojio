//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define PIECES 6
#define EMPTY 0

typedef struct {
    char board[SIZE][SIZE];
    int turn;
} ChessBoard;

void initBoard(ChessBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->board[i][j] = EMPTY;
        }
    }
    board->turn = 0;
}

void printBoard(ChessBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board->board[i][j]);
        }
        printf("\n");
    }
}

int isLegalMove(ChessBoard *board, int fromRow, int fromCol, int toRow, int toCol) {
    if (board->board[fromRow][fromCol] == EMPTY || board->board[fromRow][fromCol] == board->turn) {
        if (board->board[toRow][toCol] == EMPTY || board->board[toRow][toCol] == board->turn * 2) {
            return 1;
        }
    }
    return 0;
}

void movePiece(ChessBoard *board, int fromRow, int fromCol, int toRow, int toCol) {
    if (!isLegalMove(board, fromRow, fromCol, toRow, toCol)) {
        printf("Invalid move!\n");
        return;
    }
    board->board[toRow][toCol] = board->board[fromRow][fromCol];
    board->board[fromRow][fromCol] = EMPTY;
    board->turn++;
}

int main() {
    ChessBoard board;
    initBoard(&board);
    int player = 0;
    while (1) {
        printBoard(&board);
        int choice;
        scanf("%d", &choice);
        if (choice >= 1 && choice <= SIZE) {
            int row = (choice - 1) / 3;
            int col = (choice - 1) % 3;
            if (board.board[row][col] == EMPTY) {
                movePiece(&board, row, col, row, col);
            } else if (board.board[row][col]!= player) {
                movePiece(&board, row, col, row, col);
                player =!player;
            }
        } else if (choice == 0) {
            break;
        }
    }
    return 0;
}