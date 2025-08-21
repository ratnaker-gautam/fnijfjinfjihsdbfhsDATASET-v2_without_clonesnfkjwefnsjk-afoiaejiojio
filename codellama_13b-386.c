//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: retro
// Game of Life - Retro Style

#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 10

int grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void game_of_life() {
    while (1) {
        int neighbors;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                neighbors = 0;
                for (int k = i - 1; k <= i + 1; k++) {
                    for (int l = j - 1; l <= j + 1; l++) {
                        if (k >= 0 && k < HEIGHT && l >= 0 && l < WIDTH) {
                            if (grid[k][l] == 1) {
                                neighbors++;
                            }
                        }
                    }
                }
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j] = 0;
                } else if (neighbors == 3) {
                    grid[i][j] = 1;
                }
            }
        }
        print_grid();
        sleep(1);
    }
}

int main() {
    init_grid();
    print_grid();
    game_of_life();
    return 0;
}