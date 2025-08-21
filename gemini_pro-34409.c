//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
    int color;
    int king;
} piece;

typedef struct {
    piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} game;

game new_game() {
    game g;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    g.board[i][j].color = BLACK;
                    g.board[i][j].king = 0;
                } else if (i > 4) {
                    g.board[i][j].color = WHITE;
                    g.board[i][j].king = 0;
                } else {
                    g.board[i][j].color = EMPTY;
                    g.board[i][j].king = 0;
                }
            } else {
                g.board[i][j].color = EMPTY;
                g.board[i][j].king = 0;
            }
        }
    }
    g.turn = WHITE;
    return g;
}

void print_board(game g) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (g.board[i][j].color) {
                case WHITE:
                    printf("W ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case EMPTY:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

int valid_move(game g, int from_row, int from_col, int to_row, int to_col) {
    int color = g.board[from_row][from_col].color;
    int king = g.board[from_row][from_col].king;
    int diff_row = to_row - from_row;
    int diff_col = to_col - from_col;

    if (g.board[to_row][to_col].color != EMPTY) {
        return 0;
    }

    if (color == WHITE) {
        if (king) {
            if (diff_row == -1 && (diff_col == -1 || diff_col == 1)) {
                return 1;
            }
        } else {
            if (diff_row == -1 && diff_col == -1) {
                return 1;
            }
        }
    } else if (color == BLACK) {
        if (king) {
            if (diff_row == 1 && (diff_col == -1 || diff_col == 1)) {
                return 1;
            }
        } else {
            if (diff_row == 1 && diff_col == 1) {
                return 1;
            }
        }
    }

    return 0;
}

int make_move(game *g, int from_row, int from_col, int to_row, int to_col) {
    if (!valid_move(*g, from_row, from_col, to_row, to_col)) {
        return 0;
    }

    int color = g->board[from_row][from_col].color;
    int king = g->board[from_row][from_col].king;
    int diff_row = to_row - from_row;
    int diff_col = to_col - from_col;

    g->board[to_row][to_col] = g->board[from_row][from_col];
    g->board[from_row][from_col].color = EMPTY;
    g->board[from_row][from_col].king = 0;

    if (color == WHITE && to_row == 0) {
        g->board[to_row][to_col].king = 1;
    } else if (color == BLACK && to_row == 7) {
        g->board[to_row][to_col].king = 1;
    }

    if (abs(diff_row) == 2 && abs(diff_col) == 2) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;
        g->board[mid_row][mid_col].color = EMPTY;
        g->board[mid_row][mid_col].king = 0;
    }

    g->turn = (g->turn == WHITE) ? BLACK : WHITE;

    return 1;
}

int game_over(game g) {
    int white_count = 0;
    int black_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g.board[i][j].color == WHITE) {
                white_count++;
            } else if (g.board[i][j].color == BLACK) {
                black_count++;
            }
        }
    }

    if (white_count == 0) {
        return BLACK;
    } else if (black_count == 0) {
        return WHITE;
    } else {
        return 0;
    }
}

int main() {
    game g = new_game();

    print_board(g);

    while (1) {
        int from_row, from_col, to_row, to_col;
        printf("Enter move (from_row, from_col, to_row, to_col): ");
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

        if (!make_move(&g, from_row, from_col, to_row, to_col)) {
            printf("Invalid move!\n");
        } else {
            print_board(g);
            if (game_over(g)) {
                int winner = game_over(g);
                printf("Game over! %s wins!\n", (winner == WHITE) ? "White" : "Black");
                break;
            }
        }
    }

    return 0;
}