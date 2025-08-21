//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 0

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int color;
    char type;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].color = -1;
            game->board[i][j].type = ' ';
        }
    }

    // White pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].color = WHITE;
        game->board[1][i].type = 'P';
    }
    game->board[0][0].color = WHITE;
    game->board[0][0].type = 'R';
    game->board[0][1].color = WHITE;
    game->board[0][1].type = 'N';
    game->board[0][2].color = WHITE;
    game->board[0][2].type = 'B';
    game->board[0][3].color = WHITE;
    game->board[0][3].type = 'Q';
    game->board[0][4].color = WHITE;
    game->board[0][4].type = 'K';
    game->board[0][5].color = WHITE;
    game->board[0][5].type = 'B';
    game->board[0][6].color = WHITE;
    game->board[0][6].type = 'N';
    game->board[0][7].color = WHITE;
    game->board[0][7].type = 'R';

    // Black pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[6][i].color = BLACK;
        game->board[6][i].type = 'P';
    }
    game->board[7][0].color = BLACK;
    game->board[7][0].type = 'R';
    game->board[7][1].color = BLACK;
    game->board[7][1].type = 'N';
    game->board[7][2].color = BLACK;
    game->board[7][2].type = 'B';
    game->board[7][3].color = BLACK;
    game->board[7][3].type = 'Q';
    game->board[7][4].color = BLACK;
    game->board[7][4].type = 'K';
    game->board[7][5].color = BLACK;
    game->board[7][5].type = 'B';
    game->board[7][6].color = BLACK;
    game->board[7][6].type = 'N';
    game->board[7][7].color = BLACK;
    game->board[7][7].type = 'R';

    game->turn = WHITE;
}

void print_board(Game *game) {
    printf("  a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].color == WHITE) {
                printf(" W");
            } else if (game->board[i][j].color == BLACK) {
                printf(" B");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, Position src, Position dst) {
    if (src.x < 0 || src.x >= BOARD_SIZE || src.y < 0 || src.y >= BOARD_SIZE) {
        return 0;
    }
    if (dst.x < 0 || dst.x >= BOARD_SIZE || dst.y < 0 || dst.y >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[src.x][src.y].color == -1) {
        return 0;
    }
    if (game->board[src.x][src.y].color == game->board[dst.x][dst.y].color) {
        return 0;
    }
    return 1;
}

void move_piece(Game *game, Position src, Position dst) {
    game->board[dst.x][dst.y] = game->board[src.x][src.y];
    game->board[src.x][src.y].color = -1;
    game->board[src.x][src.y].type = ' ';
    game->turn = -game->turn;
}

int main() {
    Game game;

    init_game(&game);
    print_board(&game);

    while (1) {
        Position src, dst;
        printf("Enter the source position: ");
        scanf(" %c%d", &src.y, &src.x);
        src.x--;
        src.y--;
        printf("Enter the destination position: ");
        scanf(" %c%d", &dst.y, &dst.x);
        dst.x--;
        dst.y--;

        if (!is_valid_move(&game, src, dst)) {
            printf("Invalid move!\n");
            continue;
        }

        move_piece(&game, src, dst);
        print_board(&game);

        if (game.turn == WHITE) {
            printf("White's turn\n");
        } else {
            printf("Black's turn\n");
        }
    }

    return 0;
}