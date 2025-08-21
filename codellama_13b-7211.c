//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_GRID_SIZE 5
#define BINGO_CELLS_PER_LINE 5

typedef struct {
    int row;
    int col;
    int value;
    int marked;
} bingo_cell_t;

typedef struct {
    bingo_cell_t grid[BINGO_GRID_SIZE][BINGO_CELLS_PER_LINE];
    int called_numbers[BINGO_GRID_SIZE];
    int called_numbers_count;
    int game_over;
} bingo_game_t;

void init_game(bingo_game_t* game) {
    int i, j;

    for (i = 0; i < BINGO_GRID_SIZE; i++) {
        for (j = 0; j < BINGO_CELLS_PER_LINE; j++) {
            game->grid[i][j].row = i;
            game->grid[i][j].col = j;
            game->grid[i][j].value = i * BINGO_CELLS_PER_LINE + j + 1;
            game->grid[i][j].marked = 0;
        }
    }

    game->called_numbers_count = 0;
    game->game_over = 0;
}

void mark_number(bingo_game_t* game, int number) {
    int i, j;

    for (i = 0; i < BINGO_GRID_SIZE; i++) {
        for (j = 0; j < BINGO_CELLS_PER_LINE; j++) {
            if (game->grid[i][j].value == number) {
                game->grid[i][j].marked = 1;
                break;
            }
        }
    }
}

void check_for_bingo(bingo_game_t* game) {
    int i, j, k;

    for (i = 0; i < BINGO_GRID_SIZE; i++) {
        for (j = 0; j < BINGO_CELLS_PER_LINE; j++) {
            if (game->grid[i][j].marked == 1) {
                k = 0;
                for (k = 0; k < BINGO_GRID_SIZE; k++) {
                    if (game->grid[i][k].marked == 0) {
                        break;
                    }
                }

                if (k == BINGO_GRID_SIZE) {
                    printf("BINGO!\n");
                    game->game_over = 1;
                }
            }
        }
    }
}

void play_bingo(bingo_game_t* game) {
    int i, number;

    while (game->called_numbers_count < BINGO_GRID_SIZE * BINGO_CELLS_PER_LINE) {
        number = rand() % (BINGO_GRID_SIZE * BINGO_CELLS_PER_LINE);
        mark_number(game, number);
        check_for_bingo(game);

        if (game->game_over == 1) {
            break;
        }

        game->called_numbers[game->called_numbers_count++] = number;
    }
}

int main() {
    bingo_game_t game;

    init_game(&game);
    play_bingo(&game);

    return 0;
}