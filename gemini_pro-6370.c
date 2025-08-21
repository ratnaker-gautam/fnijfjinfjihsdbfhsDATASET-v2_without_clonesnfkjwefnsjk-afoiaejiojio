//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x, y;
} pos;

typedef struct {
    char piece;
    pos pos;
} piece;

typedef struct {
    piece board[8][8];
} board;

typedef struct {
    board board;
    int turn;
} game;

void init_game(game *g) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            g->board.board[i][j].piece = ' ';
        }
    }

    g->board.board[0][0].piece = 'R';
    g->board.board[0][1].piece = 'N';
    g->board.board[0][2].piece = 'B';
    g->board.board[0][3].piece = 'Q';
    g->board.board[0][4].piece = 'K';
    g->board.board[0][5].piece = 'B';
    g->board.board[0][6].piece = 'N';
    g->board.board[0][7].piece = 'R';

    for (int i = 0; i < 8; i++) {
        g->board.board[1][i].piece = 'P';
    }

    for (int i = 0; i < 8; i++) {
        g->board.board[6][i].piece = 'p';
    }

    for (int i = 0; i < 8; i++) {
        g->board.board[7][i].piece = 'r';
    }

    g->turn = 0;
}

void print_board(game *g) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c ", g->board.board[i][j].piece);
        }
        printf("\n");
    }
}

int main() {
    game g;

    init_game(&g);

    print_board(&g);

    return 0;
}