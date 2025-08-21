//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define WHITE_PIECE 'w'
#define BLACK_PIECE 'b'
#define KING_PIECE 'k'
#define EMPTY_SQUARE ' '

typedef struct {
    char piece;
    int is_king;
} square;

typedef struct {
    square board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} game;

void init_game(game *g) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    g->board[i][j].piece = BLACK_PIECE;
                } else if (i > 4) {
                    g->board[i][j].piece = WHITE_PIECE;
                } else {
                    g->board[i][j].piece = EMPTY_SQUARE;
                }
                g->board[i][j].is_king = 0;
            } else {
                g->board[i][j].piece = EMPTY_SQUARE;
            }
        }
    }
    g->current_player = WHITE_PIECE;
}

void print_board(game *g) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", 'a' + i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                printf("%c ", g->board[i][j].piece);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(game *g, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }
    if (g->board[from_row][from_col].piece == EMPTY_SQUARE) {
        return 0;
    }
    if (g->board[from_row][from_col].piece != g->current_player) {
        return 0;
    }
    if ((to_row - from_row == 1 || to_row - from_row == -1) && (to_col - from_col == 1 || to_col - from_col == -1)) {
        return 1;
    }
    if (g->board[from_row][from_col].is_king && (to_row - from_row == 2 || to_row - from_row == -2) && (to_col - from_col == 2 || to_col - from_col == -2)) {
        if (g->board[(from_row + to_row) / 2][(from_col + to_col) / 2].piece != EMPTY_SQUARE) {
            return 1;
        }
    }
    return 0;
}

void make_move(game *g, int from_row, int from_col, int to_row, int to_col) {
    if (g->board[from_row][from_col].piece != g->current_player) {
        return;
    }
    if (!is_valid_move(g, from_row, from_col, to_row, to_col)) {
        return;
    }
    if (g->board[from_row][from_col].is_king || (g->current_player == WHITE_PIECE && to_row == 0) || (g->current_player == BLACK_PIECE && to_row == BOARD_SIZE - 1)) {
        g->board[from_row][from_col].is_king = 1;
    }
    g->board[to_row][to_col] = g->board[from_row][from_col];
    g->board[from_row][from_col].piece = EMPTY_SQUARE;
    if (abs(to_row - from_row) == 2) {
        g->board[(from_row + to_row) / 2][(from_col + to_col) / 2].piece = EMPTY_SQUARE;
    }
    g->current_player = g->current_player == WHITE_PIECE ? BLACK_PIECE : WHITE_PIECE;
}

int is_game_over(game *g) {
    int white_pieces = 0;
    int black_pieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g->board[i][j].piece == WHITE_PIECE) {
                white_pieces++;
            } else if (g->board[i][j].piece == BLACK_PIECE) {
                black_pieces++;
            }
        }
    }
    if (white_pieces == 0) {
        return 1;
    }
    if (black_pieces == 0) {
        return 1;
    }
    return 0;
}

int main() {
    game g;
    init_game(&g);
    print_board(&g);
    while (!is_game_over(&g)) {
        char from_row, from_col, to_row, to_col;
        printf("Enter the starting position and the ending position (e.g. a1 b2): ");
        scanf(" %c%c %c%c", &from_row, &from_col, &to_row, &to_col);
        from_row = tolower(from_row) - 'a';
        from_col = from_col - '1';
        to_row = tolower(to_row) - 'a';
        to_col = to_col - '1';
        make_move(&g, from_row, from_col, to_row, to_col);
        print_board(&g);
    }
    if (g.current_player == WHITE_PIECE) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }
    return 0;
}