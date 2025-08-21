//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

#define ALIVE '#'
#define DEAD '.'

char grid[HEIGHT][WIDTH];

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void update_grid() {
    char new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int num_alive = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH && !(k == 0 && l == 0) && grid[i + k][j + l] == ALIVE) {
                        num_alive++;
                    }
                }
            }

            if (grid[i][j] == ALIVE) {
                if (num_alive == 2 || num_alive == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            } else if (num_alive == 3) {
                new_grid[i][j] = ALIVE;
            } else {
                new_grid[i][j] = DEAD;
            }
        }
    }

    memcpy(grid, new_grid, sizeof(grid));
}

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }

    // Add some random living cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < 10) {
                grid[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    initialize_grid();

    while (1) {
        print_grid();
        update_grid();

        // Wait for a key press
        getchar();
    }

    return 0;
}