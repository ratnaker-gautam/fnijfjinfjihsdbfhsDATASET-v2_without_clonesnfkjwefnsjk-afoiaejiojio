//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    BLACK,
    WHITE
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Piece current_player;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j] = EMPTY;
            } else if (i < 3) {
                game->board[i][j] = BLACK;
            } else if (i > 4) {
                game->board[i][j] = WHITE;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->current_player = BLACK;
}

void print_board(Game *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY:
                    printf("  ");
                    break;
                case BLACK:
                    printf("⬛");
                    break;
                case WHITE:
                    printf("⬜");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE) {
        return 0;
    }
    if (x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[x1][y1] == EMPTY) {
        return 0;
    }
    if (game->board[x1][y1] == game->current_player) {
        return 1;
    }
    return 0;
}

int is_capture_move(Game *game, int x1, int y1, int x2, int y2) {
    if (!is_valid_move(game, x1, y1, x2, y2)) {
        return 0;
    }
    if (abs(x2 - x1) == 1 && abs(y2 - y1) == 1) {
        return 0;
    }
    if (game->board[(x1 + x2) / 2][(y1 + y2) / 2] == game->current_player) {
        return 0;
    }
    return 1;
}

void make_move(Game *game, int x1, int y1, int x2, int y2) {
    if (!is_valid_move(game, x1, y1, x2, y2)) {
        return;
    }
    if (is_capture_move(game, x1, y1, x2, y2)) {
        game->board[(x1 + x2) / 2][(y1 + y2) / 2] = EMPTY;
    }
    game->board[x2][y2] = game->board[x1][y1];
    game->board[x1][y1] = EMPTY;
    if (game->current_player == BLACK) {
        game->current_player = WHITE;
    } else {
        game->current_player = BLACK;
    }
}

int is_game_over(Game *game) {
    int black_count = 0;
    int white_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == BLACK) {
                black_count++;
            } else if (game->board[i][j] == WHITE) {
                white_count++;
            }
        }
    }
    if (black_count == 0) {
        return WHITE;
    } else if (white_count == 0) {
        return BLACK;
    } else {
        return -1;
    }
}

int main() {
    Game game;
    init_game(&game);

    while (is_game_over(&game) == -1) {
        print_board(&game);
        printf("It is %s's turn.\n", game.current_player == BLACK ? "Black" : "White");
        int x1, y1, x2, y2;
        printf("Enter the coordinates of the piece you want to move (x1, y1): ");
        scanf("%d %d", &x1, &y1);
        printf("Enter the coordinates of the square you want to move to (x2, y2): ");
        scanf("%d %d", &x2, &y2);
        make_move(&game, x1 - 1, y1 - 1, x2 - 1, y2 - 1);
    }

    print_board(&game);
    if (is_game_over(&game) == BLACK) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }

    return 0;
}