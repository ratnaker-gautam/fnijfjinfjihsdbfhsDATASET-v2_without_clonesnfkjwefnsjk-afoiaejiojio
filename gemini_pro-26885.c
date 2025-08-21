//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE 2

typedef struct {
    int row;
    int col;
} position;

typedef struct {
    int type;
    position pos;
} piece;

typedef struct {
    piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} game;

game new_game() {
    game g;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            g.board[i][j].type = EMPTY;
            g.board[i][j].pos.row = i;
            g.board[i][j].pos.col = j;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            g.board[i][j].type = BLACK;
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            g.board[i][j].type = WHITE;
        }
    }

    g.turn = BLACK;

    return g;
}

void print_board(game g) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", 'a' + i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g.board[i][j].type == EMPTY) {
                printf("- ");
            } else if (g.board[i][j].type == BLACK) {
                printf("B ");
            } else if (g.board[i][j].type == WHITE) {
                printf("W ");
            }
        }
        printf("\n");
    }
}

int valid_move(game g, piece p, position new_pos) {
    if (new_pos.row < 0 || new_pos.row >= BOARD_SIZE || new_pos.col < 0 || new_pos.col >= BOARD_SIZE) {
        return 0;
    }

    if (g.board[new_pos.row][new_pos.col].type != EMPTY) {
        return 0;
    }

    if (g.turn == BLACK && p.pos.row - new_pos.row == 1) {
        return 1;
    }

    if (g.turn == WHITE && new_pos.row - p.pos.row == 1) {
        return 1;
    }

    return 0;
}

int make_move(game *g, piece p, position new_pos) {
    if (!valid_move(*g, p, new_pos)) {
        return 0;
    }

    g->board[new_pos.row][new_pos.col] = p;
    g->board[p.pos.row][p.pos.col].type = EMPTY;
    p.pos = new_pos;

    g->turn = g->turn == BLACK ? WHITE : BLACK;

    return 1;
}

int main() {
    game g = new_game();

    print_board(g);

    while (1) {
        int row, col;
        char input[3];

        printf("Enter your move (e.g. a1 b2): ");
        scanf("%s", input);

        row = input[1] - '1';
        col = input[0] - 'a';

        piece p = g.board[row][col];

        if (p.type != g.turn) {
            printf("Invalid move: It's not your turn to move.\n");
            continue;
        }

        row = input[3] - '1';
        col = input[2] - 'a';

        position new_pos = {row, col};

        if (!make_move(&g, p, new_pos)) {
            printf("Invalid move: You can't move there.\n");
            continue;
        }

        print_board(g);
    }

    return 0;
}