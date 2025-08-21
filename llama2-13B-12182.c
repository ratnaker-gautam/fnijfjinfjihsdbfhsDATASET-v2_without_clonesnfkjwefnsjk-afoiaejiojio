//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Function to generate a random number between 0 and 1
int random_number(void) {
    return (rand() % 101) / 100;
}

// Function to draw a cell
void draw_cell(int x, int y, int alive) {
    if (alive) {
        printf("O");
    } else {
        printf(".");
    }
}

// Function to update the game of life
void update_game(int *grid, int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            // If the cell is alive and has two or three alive neighbors, keep it alive
            // If the cell is alive and has less than two alive neighbors, kill it
            // If the cell is dead and has exactly three alive neighbors, bring it to life
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;
                    }
                    if (grid[i + k + j * width] == 1) {
                        alive_neighbors++;
                    }
                }
            }
            if (grid[i + j * width] == 1 && alive_neighbors >= 2 && alive_neighbors <= 3) {
                grid[i + j * width] = 1;
            } else if (grid[i + j * width] == 0 && alive_neighbors == 3) {
                grid[i + j * width] = 1;
            } else {
                grid[i + j * width] = 0;
            }
        }
    }
}

int main(void) {
    int grid[WIDTH][HEIGHT] = {0};
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = random_number();
        }
    }

    for (int i = 0; i < 100; i++) {
        update_game(grid, WIDTH, HEIGHT);
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                draw_cell(j, k, grid[j][k]);
            }
            printf("\n");
        }
    }

    return 0;
}