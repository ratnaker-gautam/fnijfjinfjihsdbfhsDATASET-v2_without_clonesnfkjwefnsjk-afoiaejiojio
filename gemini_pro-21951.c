//GEMINI-pro DATASET v1.0 Category: Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 4
#define MAX_MOVES 100
#define MAX_NAME_LENGTH 20

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    EMPTY,
    PLAYER_1,
    PLAYER_2,
    DRAW
} CellState;

typedef struct {
    CellState board[BOARD_SIZE][BOARD_SIZE];
    int num_moves;
    Position moves[MAX_MOVES];
    char player_1_name[MAX_NAME_LENGTH];
    char player_2_name[MAX_NAME_LENGTH];
    CellState winner;
} GameState;

void init_game(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }

    game->num_moves = 0;
    game->winner = EMPTY;
}

void print_board(GameState *game) {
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
                    printf(". ");
                    break;
                case PLAYER_1:
                    printf("X ");
                    break;
                case PLAYER_2:
                    printf("O ");
                    break;
            }
        }
        printf("\n");
    }
}

int get_player_move(GameState *game, CellState player) {
    int move;

    do {
        printf("%s's turn: ", player == PLAYER_1 ? game->player_1_name : game->player_2_name);
        scanf("%d", &move);
    } while (move < 1 || move > BOARD_SIZE * BOARD_SIZE || game->board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] != EMPTY);

    return move;
}

void make_move(GameState *game, CellState player, int move) {
    game->board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] = player;
    game->moves[game->num_moves] = (Position) {(move - 1) / BOARD_SIZE, (move - 1) % BOARD_SIZE};
    game->num_moves++;
}

CellState check_winner(GameState *game) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i][0] != EMPTY && game->board[i][0] == game->board[i][1] && game->board[i][1] == game->board[i][2] && game->board[i][2] == game->board[i][3]) {
            return game->board[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game->board[0][i] != EMPTY && game->board[0][i] == game->board[1][i] && game->board[1][i] == game->board[2][i] && game->board[2][i] == game->board[3][i]) {
            return game->board[0][i];
        }
    }

    // Check diagonals
    if (game->board[0][0] != EMPTY && game->board[0][0] == game->board[1][1] && game->board[1][1] == game->board[2][2] && game->board[2][2] == game->board[3][3]) {
        return game->board[0][0];
    }

    if (game->board[3][0] != EMPTY && game->board[3][0] == game->board[2][1] && game->board[2][1] == game->board[1][2] && game->board[1][2] == game->board[0][3]) {
        return game->board[3][0];
    }

    return EMPTY;
}

void play_game() {
    GameState game;

    init_game(&game);

    printf("Player 1 name: ");
    scanf("%s", game.player_1_name);

    printf("Player 2 name: ");
    scanf("%s", game.player_2_name);

    while (game.winner == EMPTY && game.num_moves < MAX_MOVES) {
        print_board(&game);

        int move = get_player_move(&game, PLAYER_1);
        make_move(&game, PLAYER_1, move);

        game.winner = check_winner(&game);

        if (game.winner == EMPTY) {
            move = get_player_move(&game, PLAYER_2);
            make_move(&game, PLAYER_2, move);

            game.winner = check_winner(&game);
        }
    }

    print_board(&game);

    if (game.winner == DRAW) {
        printf("Draw!\n");
    } else {
        printf("%s wins!\n", game.winner == PLAYER_1 ? game.player_1_name : game.player_2_name);
    }
}

int main() {
    play_game();

    return 0;
}