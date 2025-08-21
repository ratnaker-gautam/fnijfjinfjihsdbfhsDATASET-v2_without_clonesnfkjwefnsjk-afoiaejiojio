//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define CELLS ROWS * COLS
#define MAX_MOVES 9

enum cell_value {
    EMPTY,
    PLAYER_1,
    PLAYER_2
};

enum game_state {
    WIN_PLAYER_1,
    WIN_PLAYER_2,
    DRAW
};

struct cell {
    enum cell_value value;
};

struct board {
    struct cell cells[CELLS];
};

struct game {
    struct board board;
    int player_1_moves;
    int player_2_moves;
    enum game_state state;
};

void init_board(struct board *board) {
    for (int i = 0; i < CELLS; i++) {
        board->cells[i].value = EMPTY;
    }
}

void print_board(struct board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            switch (board->cells[i * COLS + j].value) {
                case EMPTY:
                    printf(" ");
                    break;
                case PLAYER_1:
                    printf("X");
                    break;
                case PLAYER_2:
                    printf("O");
                    break;
            }
        }
        printf("\n");
    }
}

void make_move(struct board *board, int player, int row, int col) {
    if (board->cells[row * COLS + col].value != EMPTY) {
        printf("Invalid move\n");
        return;
    }
    board->cells[row * COLS + col].value = player;
}

void random_move(struct board *board, int player) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    make_move(board, player, row, col);
}

void print_result(struct game *game) {
    switch (game->state) {
        case WIN_PLAYER_1:
            printf("Player 1 wins\n");
            break;
        case WIN_PLAYER_2:
            printf("Player 2 wins\n");
            break;
        case DRAW:
            printf("Draw\n");
            break;
    }
}

void update_state(struct game *game) {
    int moves = 0;
    for (int i = 0; i < CELLS; i++) {
        if (game->board.cells[i].value != EMPTY) {
            moves++;
        }
    }
    if (moves >= MAX_MOVES) {
        game->state = DRAW;
    } else {
        game->state = WIN_PLAYER_1;
        for (int i = 0; i < CELLS; i++) {
            if (game->board.cells[i].value == PLAYER_1) {
                for (int j = 0; j < CELLS; j++) {
                    if (game->board.cells[j].value == PLAYER_2) {
                        game->state = WIN_PLAYER_2;
                        break;
                    }
                }
            }
        }
    }
}

void play_game(struct game *game) {
    init_board(&game->board);
    game->player_1_moves = 0;
    game->player_2_moves = 0;
    game->state = WIN_PLAYER_1;

    while (game->state != DRAW && game->state != WIN_PLAYER_2) {
        random_move(&game->board, PLAYER_1);
        game->player_1_moves++;
        update_state(game);

        random_move(&game->board, PLAYER_2);
        game->player_2_moves++;
        update_state(game);
    }

    print_result(game);
}

int main() {
    struct game game;
    play_game(&game);
    return 0;
}