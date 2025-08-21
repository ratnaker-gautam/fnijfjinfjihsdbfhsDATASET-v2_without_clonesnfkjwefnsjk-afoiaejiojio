//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100
#define DELAY 100

void print_grid(char grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_grid(char grid[WIDTH][HEIGHT]) {
    char new_grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = 0;
            if (i > 0 && j > 0 && grid[i - 1][j - 1] == 1) {
                neighbors++;
            }
            if (i > 0 && grid[i - 1][j] == 1) {
                neighbors++;
            }
            if (i > 0 && j < HEIGHT - 1 && grid[i - 1][j + 1] == 1) {
                neighbors++;
            }
            if (j > 0 && grid[i][j - 1] == 1) {
                neighbors++;
            }
            if (j < HEIGHT - 1 && grid[i][j + 1] == 1) {
                neighbors++;
            }
            if (i < WIDTH - 1 && j > 0 && grid[i + 1][j - 1] == 1) {
                neighbors++;
            }
            if (i < WIDTH - 1 && grid[i + 1][j] == 1) {
                neighbors++;
            }
            if (i < WIDTH - 1 && j < HEIGHT - 1 && grid[i + 1][j + 1] == 1) {
                neighbors++;
            }

            if (grid[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[i][j] = 0;
                } else {
                    new_grid[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    char grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
        }
    }

    while (1) {
        print_grid(grid);
        update_grid(grid);
        sleep(DELAY);
    }

    return 0;
}