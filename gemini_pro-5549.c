//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECE_BLACK 'B'
#define PIECE_WHITE 'W'
#define PIECE_EMPTY ' '

typedef struct {
    char piece;
    int x;
    int y;
} piece;

typedef struct {
    piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} game;

void init_game(game *g) {
    g->turn = PIECE_BLACK;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    g->board[i][j].piece = PIECE_BLACK;
                } else if (i > 4) {
                    g->board[i][j].piece = PIECE_WHITE;
                } else {
                    g->board[i][j].piece = PIECE_EMPTY;
                }
            } else {
                g->board[i][j].piece = PIECE_EMPTY;
            }
            g->board[i][j].x = i;
            g->board[i][j].y = j;
        }
    }
}

void print_board(game *g) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", g->board[i][j].piece);
        }
        printf("\n");
    }
}

int is_valid_move(game *g, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
        x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
        return 0;
    }
    if (g->board[x1][y1].piece == PIECE_EMPTY) {
        return 0;
    }
    if (g->board[x1][y1].piece == g->turn && g->board[x2][y2].piece == PIECE_EMPTY) {
        return 1;
    }
    if (g->board[x1][y1].piece == g->turn && g->board[x2][y2].piece == g->turn * -1) {
        if (abs(x1 - x2) == 2 && abs(y1 - y2) == 2) {
            return 1;
        }
    }
    return 0;
}

void make_move(game *g, int x1, int y1, int x2, int y2) {
    if (!is_valid_move(g, x1, y1, x2, y2)) {
        return;
    }
    g->board[x2][y2].piece = g->board[x1][y1].piece;
    g->board[x1][y1].piece = PIECE_EMPTY;
    if (abs(x1 - x2) == 2 && abs(y1 - y2) == 2) {
        g->board[(x1 + x2) / 2][(y1 + y2) / 2].piece = PIECE_EMPTY;
    }
    g->turn *= -1;
}

int is_game_over(game *g) {
    int black_count = 0;
    int white_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g->board[i][j].piece == PIECE_BLACK) {
                black_count++;
            } else if (g->board[i][j].piece == PIECE_WHITE) {
                white_count++;
            }
        }
    }
    if (black_count == 0 || white_count == 0) {
        return 1;
    }
    return 0;
}

int main() {
    game g;
    init_game(&g);

    while (!is_game_over(&g)) {
        print_board(&g);
        printf("%s's turn:\n", g.turn == PIECE_BLACK ? "Black" : "White");

        int x1, y1, x2, y2;
        printf("Enter move (x1, y1, x2, y2): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        make_move(&g, x1 - 1, y1 - 1, x2 - 1, y2 - 1);
    }

    print_board(&g);
    printf("%s wins!\n", g.turn == PIECE_BLACK ? "Black" : "White");

    return 0;
}