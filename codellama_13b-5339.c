//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
    char cells[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;
} GameOfLife;

void initialize_game(GameOfLife *game) {
    game->rows = 10;
    game->cols = 10;
    for (int i = 0; i < game->rows; i++) {
        for (int j = 0; j < game->cols; j++) {
            game->cells[i][j] = ' ';
        }
    }
}

void print_game(GameOfLife *game) {
    for (int i = 0; i < game->rows; i++) {
        for (int j = 0; j < game->cols; j++) {
            printf("%c", game->cells[i][j]);
        }
        printf("\n");
    }
}

void update_game(GameOfLife *game) {
    for (int i = 0; i < game->rows; i++) {
        for (int j = 0; j < game->cols; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    if (i + k < 0 || i + k >= game->rows || j + l < 0 || j + l >= game->cols) continue;
                    if (game->cells[i + k][j + l] == '*') neighbors++;
                }
            }
            if (game->cells[i][j] == '*') {
                if (neighbors < 2 || neighbors > 3) game->cells[i][j] = ' ';
            } else {
                if (neighbors == 3) game->cells[i][j] = '*';
            }
        }
    }
}

int main() {
    GameOfLife game;
    initialize_game(&game);
    print_game(&game);
    update_game(&game);
    print_game(&game);
    return 0;
}