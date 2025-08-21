//Falcon2-11B DATASET v1.0 Category: Chess engine ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RANK_SIZE 8
#define FILE_SIZE 8

typedef enum {
    WHITE,
    BLACK
} Color;

typedef struct Piece {
    int rank;
    int file;
    Color color;
    char symbol;
} Piece;

typedef struct Board {
    Piece pieces[64];
} Board;

typedef struct Move {
    int fromRank;
    int fromFile;
    int toRank;
    int toFile;
    char piece;
} Move;

void printBoard(Board board) {
    int i, j;
    for (i = 0; i < RANK_SIZE; i++) {
        for (j = 0; j < FILE_SIZE; j++) {
            if (board.pieces[i * FILE_SIZE + j].rank == i &&
                board.pieces[i * FILE_SIZE + j].file == j) {
                printf("%c", board.pieces[i * FILE_SIZE + j].symbol);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printMove(Move move) {
    printf("%c from (%d,%d) to (%d,%d)\n", move.piece, move.fromRank, move.fromFile, move.toRank, move.toFile);
}

int main() {
    Board board;
    Move move;

    // Initialize board
    for (int i = 0; i < RANK_SIZE; i++) {
        for (int j = 0; j < FILE_SIZE; j++) {
            board.pieces[i * FILE_SIZE + j].rank = i;
            board.pieces[i * FILE_SIZE + j].file = j;
            board.pieces[i * FILE_SIZE + j].color = WHITE;
            board.pieces[i * FILE_SIZE + j].symbol = 'K';
        }
    }

    // Make a move
    move.fromRank = 5;
    move.fromFile = 3;
    move.toRank = 6;
    move.toFile = 4;
    move.piece = 'P';
    printMove(move);

    // Print board
    printBoard(board);

    return 0;
}