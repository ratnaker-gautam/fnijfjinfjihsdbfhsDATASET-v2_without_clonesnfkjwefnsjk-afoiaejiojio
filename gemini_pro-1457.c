//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 3

typedef struct {
    int x;
    int y;
} Move;

typedef enum {
    X,
    O,
    EMPTY
} Player;

typedef struct {
    Player board[BOARD_SIZE][BOARD_SIZE];
    Player current_player;
    bool game_over;
    Move last_move;
} Game;

void print_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case X:
                    printf("X");
                    break;
                case O:
                    printf("O");
                    break;
                case EMPTY:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }
}

bool is_valid_move(Game *game, Move move) {
    return move.x >= 0 && move.x < BOARD_SIZE &&
           move.y >= 0 && move.y < BOARD_SIZE &&
           game->board[move.x][move.y] == EMPTY;
}

void make_move(Game *game, Move move) {
    game->board[move.x][move.y] = game->current_player;
    game->last_move = move;
    game->current_player = game->current_player == X ? O : X;
}

bool is_winner(Game *game, Player player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        bool win = true;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] != player) {
                win = false;
                break;
            }
        }
        if (win) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        bool win = true;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (game->board[i][j] != player) {
                win = false;
                break;
            }
        }
        if (win) {
            return true;
        }
    }

    // Check diagonals
    bool win = true;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i][i] != player) {
            win = false;
            break;
        }
    }
    if (win) {
        return true;
    }

    win = true;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i][BOARD_SIZE - 1 - i] != player) {
            win = false;
            break;
        }
    }
    if (win) {
        return true;
    }

    return false;
}

bool is_tie(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

Move get_ai_move(Game *game) {
    // Check if there is a winning move
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                Move move = {i, j};
                if (is_valid_move(game, move) && is_winner(game, game->current_player)) {
                    return move;
                }
            }
        }
    }

    // Check if there is a blocking move
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                Move move = {i, j};
                if (is_valid_move(game, move) && is_winner(game, game->current_player == X ? O : X)) {
                    return move;
                }
            }
        }
    }

    // Choose a random empty square
    while (true) {
        Move move = {rand() % BOARD_SIZE, rand() % BOARD_SIZE};
        if (is_valid_move(game, move)) {
            return move;
        }
    }
}

void play_game() {
    Game game;
    game.current_player = X;
    game.game_over = false;

    while (!game.game_over) {
        print_board(&game);

        if (game.current_player == X) {
            // Get player input
            int x, y;
            printf("Enter your move (row, column): ");
            scanf("%d %d", &x, &y);

            Move move = {x, y};
            if (!is_valid_move(&game, move)) {
                printf("Invalid move. Try again.\n");
                continue;
            }

            make_move(&game, move);
        } else {
            // Get AI move
            Move move = get_ai_move(&game);
            make_move(&game, move);
        }

        if (is_winner(&game, game.current_player)) {
            print_board(&game);
            printf("%s wins!\n", game.current_player == X ? "X" : "O");
            game.game_over = true;
        } else if (is_tie(&game)) {
            print_board(&game);
            printf("Tie game!\n");
            game.game_over = true;
        }
    }
}

int main() {
    play_game();
    return 0;
}