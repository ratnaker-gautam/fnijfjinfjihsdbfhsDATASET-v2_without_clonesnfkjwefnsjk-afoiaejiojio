//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: paranoid
/*
 * A paranoid style Game of Life example program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int row;
    int col;
} coordinate_t;

typedef struct {
    int alive;
    int row;
    int col;
} cell_t;

cell_t cells[ROWS][COLS];

void init_cells() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            cells[row][col].alive = 0;
            cells[row][col].row = row;
            cells[row][col].col = col;
        }
    }
}

void print_cells() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (cells[row][col].alive == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_cells() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int alive_neighbors = 0;
            for (int r = row - 1; r <= row + 1; r++) {
                for (int c = col - 1; c <= col + 1; c++) {
                    if (r >= 0 && r < ROWS && c >= 0 && c < COLS && cells[r][c].alive == 1) {
                        alive_neighbors++;
                    }
                }
            }
            if (alive_neighbors == 3) {
                cells[row][col].alive = 1;
            } else if (alive_neighbors == 2) {
                cells[row][col].alive = cells[row][col].alive;
            } else {
                cells[row][col].alive = 0;
            }
        }
    }
}

void run_game_of_life() {
    init_cells();
    for (int i = 0; i < 100; i++) {
        print_cells();
        update_cells();
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    run_game_of_life();
    return 0;
}