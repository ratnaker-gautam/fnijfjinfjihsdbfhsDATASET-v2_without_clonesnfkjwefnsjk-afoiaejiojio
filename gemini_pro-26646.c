//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char type;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].type = ' ';
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].type = 'b';
            }
        }
    }

    for (int i = 5; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].type = 'r';
            }
        }
    }

    game->turn = 'b';
}

void print_game(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j].type);
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, Position from, Position to) {
    Piece piece = game->board[from.x][from.y];

    if (piece.type == ' ') {
        return 0;
    }

    if (game->turn != piece.type) {
        return 0;
    }

    int dx = to.x - from.x;
    int dy = to.y - from.y;

    if (piece.type == 'b') {
        if (dx != -1 || dy != -1) {
            return 0;
        }
    } else if (piece.type == 'r') {
        if (dx != 1 || dy != 1) {
            return 0;
        }
    }

    if (game->board[to.x][to.y].type != ' ') {
        return 0;
    }

    return 1;
}

void make_move(Game *game, Position from, Position to) {
    Piece piece = game->board[from.x][from.y];

    game->board[to.x][to.y] = piece;
    game->board[from.x][from.y].type = ' ';

    if (abs(to.x - from.x) == 2) {
        int x = (from.x + to.x) / 2;
        int y = (from.y + to.y) / 2;

        game->board[x][y].type = ' ';
    }

    if (to.x == 0 || to.x == BOARD_SIZE - 1) {
        piece.type = toupper(piece.type);
    }

    game->turn = game->turn == 'b' ? 'r' : 'b';
}

int is_game_over(Game *game) {
    int black_count = 0;
    int red_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].type == 'b') {
                black_count++;
            } else if (game->board[i][j].type == 'r') {
                red_count++;
            }
        }
    }

    if (black_count == 0) {
        return 1;
    } else if (red_count == 0) {
        return 2;
    } else {
        return 0;
    }
}

int main() {
    Game game;

    init_game(&game);

    print_game(&game);

    while (1) {
        char from_str[3];
        char to_str[3];

        printf("From: ");
        scanf("%s", from_str);

        printf("To: ");
        scanf("%s", to_str);

        Position from = {from_str[0] - 'a', from_str[1] - '1'};
        Position to = {to_str[0] - 'a', to_str[1] - '1'};

        if (is_valid_move(&game, from, to)) {
            make_move(&game, from, to);

            print_game(&game);
        } else {
            printf("Invalid move.\n");
        }

        int game_over = is_game_over(&game);

        if (game_over == 1) {
            printf("Black wins!\n");
            break;
        } else if (game_over == 2) {
            printf("Red wins!\n");
            break;
        }
    }

    return 0;
}