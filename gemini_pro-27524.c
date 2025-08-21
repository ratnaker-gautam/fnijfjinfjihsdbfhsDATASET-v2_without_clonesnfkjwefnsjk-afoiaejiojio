//GEMINI-pro DATASET v1.0 Category: Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECES 12
#define PAWN 0
#define KNIGHT 1
#define BISHOP 2
#define ROOK 3
#define QUEEN 4
#define KING 5

typedef struct {
    int type;
    int color;
    int x;
    int y;
} piece;

piece board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = 0;
            board[i][j].color = 0;
            board[i][j].x = i;
            board[i][j].y = j;
        }
    }

    // White pieces
    board[0][0].type = ROOK;
    board[0][0].color = 1;
    board[0][1].type = KNIGHT;
    board[0][1].color = 1;
    board[0][2].type = BISHOP;
    board[0][2].color = 1;
    board[0][3].type = QUEEN;
    board[0][3].color = 1;
    board[0][4].type = KING;
    board[0][4].color = 1;
    board[0][5].type = BISHOP;
    board[0][5].color = 1;
    board[0][6].type = KNIGHT;
    board[0][6].color = 1;
    board[0][7].type = ROOK;
    board[0][7].color = 1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].type = PAWN;
        board[1][i].color = 1;
    }

    // Black pieces
    board[7][0].type = ROOK;
    board[7][0].color = 2;
    board[7][1].type = KNIGHT;
    board[7][1].color = 2;
    board[7][2].type = BISHOP;
    board[7][2].color = 2;
    board[7][3].type = QUEEN;
    board[7][3].color = 2;
    board[7][4].type = KING;
    board[7][4].color = 2;
    board[7][5].type = BISHOP;
    board[7][5].color = 2;
    board[7][6].type = KNIGHT;
    board[7][6].color = 2;
    board[7][7].type = ROOK;
    board[7][7].color = 2;

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[6][i].type = PAWN;
        board[6][i].color = 2;
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].type == 0) {
                printf(" ");
            } else if (board[i][j].color == 1) {
                printf("W");
            } else {
                printf("B");
            }
        }
        printf("\n");
    }
}

int main() {
    initialize_board();
    print_board();

    return 0;
}