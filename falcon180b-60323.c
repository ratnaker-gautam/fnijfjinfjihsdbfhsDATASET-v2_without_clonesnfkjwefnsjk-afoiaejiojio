//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECE_NONE 0
#define PIECE_PAWN 1
#define PIECE_ROOK 2
#define PIECE_KNIGHT 3
#define PIECE_BISHOP 4
#define PIECE_QUEEN 5
#define PIECE_KING 6

struct Piece {
    int type;
    int color;
    int position;
};

struct Board {
    struct Piece pieces[BOARD_SIZE][BOARD_SIZE];
};

void initializeBoard(struct Board* board) {
    int i, j;
    for(i=0; i<BOARD_SIZE; i++) {
        for(j=0; j<BOARD_SIZE; j++) {
            board->pieces[i][j].type = PIECE_NONE;
        }
    }
}

int isValidMove(int fromX, int fromY, int toX, int toY, struct Board* board) {
    if(fromX < 0 || fromX >= BOARD_SIZE || fromY < 0 || fromY >= BOARD_SIZE) {
        return 0;
    }
    if(toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) {
        return 0;
    }
    if(board->pieces[fromX][fromY].type == PIECE_NONE) {
        return 0;
    }
    if(board->pieces[toX][toY].type!= PIECE_NONE) {
        return 0;
    }
    return 1;
}

void printBoard(struct Board* board) {
    int i, j;
    for(i=0; i<BOARD_SIZE; i++) {
        for(j=0; j<BOARD_SIZE; j++) {
            if(board->pieces[i][j].type == PIECE_NONE) {
                printf("-");
            } else {
                printf("%c", 'A' + board->pieces[i][j].type);
            }
        }
        printf("\n");
    }
}

int main() {
    struct Board board;
    initializeBoard(&board);
    int x, y;
    while(1) {
        printf("Enter move (e.g. e2e4): ");
        scanf("%d%d", &x, &y);
        if(isValidMove(x, y, x+1, y+1, &board)) {
            board.pieces[x][y].position = x+1;
            board.pieces[x+1][y+1].position = x;
            board.pieces[x+1][y+1].color = board.pieces[x][y].color;
            board.pieces[x][y].color ^= 1;
        }
        printBoard(&board);
    }
    return 0;
}