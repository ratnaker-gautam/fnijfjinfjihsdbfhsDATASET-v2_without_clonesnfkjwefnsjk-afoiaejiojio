//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define RED 1
#define BLACK 2
#define KING 4

typedef struct {
    int player;
    int type;
} piece;

typedef struct {
    piece board[8][8];
    bool turn;
} game;

void print_board(game* g) {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < 8; ++i) {
        printf("%d ", i + 1);
        for (int j = 0; j < 8; ++j) {
            if (g->board[i][j].player == 0) {
                printf("  ");
            } else if (g->board[i][j].player == RED) {
                printf("R ");
            } else if (g->board[i][j].player == BLACK) {
                printf("B ");
            } else if (g->board[i][j].player == RED && g->board[i][j].type == KING) {
                printf("RK ");
            } else if (g->board[i][j].player == BLACK && g->board[i][j].type == KING) {
                printf("BK ");
            }
        }
        printf("\n");
    }
}

bool is_valid_move(game* g, int from_x, int from_y, int to_x, int to_y) {
    if (from_x < 0 || from_x >= 8 || from_y < 0 || from_y >= 8) {
        return false;
    }
    if (to_x < 0 || to_x >= 8 || to_y < 0 || to_y >= 8) {
        return false;
    }
    if (g->board[from_x][from_y].player == 0) {
        return false;
    }
    if (g->board[from_x][from_y].player != g->turn) {
        return false;
    }
    if (g->board[to_x][to_y].player != 0) {
        return false;
    }
    int diff_x = abs(to_x - from_x);
    int diff_y = abs(to_y - from_y);
    if (diff_x != diff_y) {
        return false;
    }
    if (diff_x == 1) {
        return true;
    }
    if (diff_x == 2) {
        int mid_x = (from_x + to_x) / 2;
        int mid_y = (from_y + to_y) / 2;
        if (g->board[mid_x][mid_y].player == 0) {
            return false;
        }
        if (g->board[mid_x][mid_y].player == g->turn) {
            return false;
        }
        return true;
    }
    return false;
}

void make_move(game* g, int from_x, int from_y, int to_x, int to_y) {
    if (!is_valid_move(g, from_x, from_y, to_x, to_y)) {
        return;
    }
    g->board[to_x][to_y] = g->board[from_x][from_y];
    g->board[from_x][from_y].player = 0;
    g->board[from_x][from_y].type = 0;
    if (abs(to_y - from_y) == 2) {
        int mid_x = (from_x + to_x) / 2;
        int mid_y = (from_y + to_y) / 2;
        g->board[mid_x][mid_y].player = 0;
        g->board[mid_x][mid_y].type = 0;
    }
    if (to_y == 0 || to_y == 7) {
        g->board[to_x][to_y].type |= KING;
    }
    g->turn = !g->turn;
}

int main() {
    game g;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            g.board[i][j].player = 0;
            g.board[i][j].type = 0;
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 8; ++j) {
            if ((i + j) % 2 == 0) {
                g.board[i][j].player = RED;
                g.board[i][j].type = 0;
            }
        }
    }
    for (int i = 5; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if ((i + j) % 2 == 0) {
                g.board[i][j].player = BLACK;
                g.board[i][j].type = 0;
            }
        }
    }
    g.turn = RED;
    int from_x, from_y, to_x, to_y;
    while (true) {
        print_board(&g);
        printf("%s's turn:\n", g.turn == RED ? "Red" : "Black");
        printf("Enter move from (x, y): ");
        scanf("%d %d", &from_x, &from_y);
        printf("Enter move to (x, y): ");
        scanf("%d %d", &to_x, &to_y);
        make_move(&g, from_x - 1, from_y - 1, to_x - 1, to_y - 1);
    }
    return 0;
}