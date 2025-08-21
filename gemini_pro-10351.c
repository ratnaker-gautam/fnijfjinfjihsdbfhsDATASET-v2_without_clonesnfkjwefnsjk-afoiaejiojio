//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 20

typedef struct {
    bool alive;
    int neighbors;
} cell_t;

cell_t grid[ROWS][COLS];

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].neighbors = 0;
        }
    }
}

void count_neighbors() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLS && (k != 0 || l != 0) && grid[i + k][j + l].alive) {
                        neighbors++;
                    }
                }
            }
            grid[i][j].neighbors = neighbors;
        }
    }
}

void update_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j].alive) {
                if (grid[i][j].neighbors < 2 || grid[i][j].neighbors > 3) {
                    grid[i][j].alive = false;
                }
            } else {
                if (grid[i][j].neighbors == 3) {
                    grid[i][j].alive = true;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j].alive ? '*' : ' ');
        }
        printf("\n");
    }
}

void game_of_life() {
    count_neighbors();
    update_grid();
    print_grid();
    game_of_life();
}

int main() {
    init_grid();
    game_of_life();
    return 0;
}