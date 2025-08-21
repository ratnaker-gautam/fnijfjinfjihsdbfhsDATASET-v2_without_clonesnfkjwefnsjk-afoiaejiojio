//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    W, B, N
} piece;

typedef struct {
    piece val;
    int king;
} square;

typedef struct {
    square board[8][8];
    int turn;
} game;

void init_game(game *g) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            g->board[i][j].val = N;
            g->board[i][j].king = 0;
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2 == 0) {
                g->board[i][j].val = B;
            }
        }
    }
    for (int i = 5; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2 == 0) {
                g->board[i][j].val = W;
            }
        }
    }
    g->turn = W;
}

void print_game(game *g) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < 8; j++) {
            if (g->board[i][j].val == W) {
                printf("W");
            } else if (g->board[i][j].val == B) {
                printf("B");
            } else {
                printf(".");
            }
            if (g->board[i][j].king) {
                printf("K");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int is_valid_move(game *g, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row > 7 || from_col < 0 || from_col > 7) {
        return 0;
    }
    if (to_row < 0 || to_row > 7 || to_col < 0 || to_col > 7) {
        return 0;
    }
    if (g->board[from_row][from_col].val == N) {
        return 0;
    }
    if (g->board[to_row][to_col].val != N) {
        return 0;
    }
    if (g->board[from_row][from_col].val == W) {
        if (to_row <= from_row) {
            return 0;
        }
        if (to_col != from_col && g->board[(from_row + to_row) / 2][(from_col + to_col) / 2].val != B) {
            return 0;
        }
    } else if (g->board[from_row][from_col].val == B) {
        if (to_row >= from_row) {
            return 0;
        }
        if (to_col != from_col && g->board[(from_row + to_row) / 2][(from_col + to_col) / 2].val != W) {
            return 0;
        }
    }
    return 1;
}

void make_move(game *g, int from_row, int from_col, int to_row, int to_col) {
    g->board[to_row][to_col].val = g->board[from_row][from_col].val;
    g->board[to_row][to_col].king = g->board[from_row][from_col].king;
    g->board[from_row][from_col].val = N;
    g->board[from_row][from_col].king = 0;
    if (g->board[to_row][to_col].val == W && to_row == 7) {
        g->board[to_row][to_col].king = 1;
    } else if (g->board[to_row][to_col].val == B && to_row == 0) {
        g->board[to_row][to_col].king = 1;
    }
}

int game_over(game *g) {
    int w_count = 0;
    int b_count = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (g->board[i][j].val == W) {
                w_count++;
            } else if (g->board[i][j].val == B) {
                b_count++;
            }
        }
    }
    if (w_count == 0) {
        return B;
    } else if (b_count == 0) {
        return W;
    } else {
        return N;
    }
}

int main() {
    game g;
    init_game(&g);
    print_game(&g);
    while (game_over(&g) == N) {
        int from_row, from_col, to_row, to_col;
        printf("Enter move for %s (from row, col to row, col): ", g.turn == W ? "White" : "Black");
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
        from_row--;
        from_col--;
        to_row--;
        to_col--;
        if (is_valid_move(&g, from_row, from_col, to_row, to_col)) {
            make_move(&g, from_row, from_col, to_row, to_col);
            print_game(&g);
        } else {
            printf("Invalid move.\n");
        }
        g.turn = g.turn == W ? B : W;
    }
    if (game_over(&g) == W) {
        printf("White wins!\n");
    } else if (game_over(&g) == B) {
        printf("Black wins!\n");
    }
    return 0;
}