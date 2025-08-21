//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20

typedef struct {
    bool living[WIDTH][HEIGHT];
} Grid;

void print_grid(const Grid *grid) {
    for (size_t y = 0; y < HEIGHT; ++y) {
        for (size_t x = 0; x < WIDTH; ++x) {
            printf(grid->living[x][y] ? "#" : ".");
        }
        printf("\n");
    }
}

bool count_neighbors(const Grid *grid, size_t x, size_t y) {
    size_t count = 0;
    for (size_t i = -1; i <= 1; ++i) {
        for (size_t j = -1; j <= 1; ++j) {
            if (x + i < WIDTH && y + j < HEIGHT && x + i >= 0 && y + j >= 0) {
                if (grid->living[x + i][y + j] != grid->living[x][y]) {
                    ++count;
                }
            }
        }
    }
    return count;
}

void next_generation(Grid *grid) {
    for (size_t y = 0; y < HEIGHT; ++y) {
        for (size_t x = 0; x < WIDTH; ++x) {
            bool living_next = false;
            size_t neighbors = count_neighbors(grid, x, y);

            if (grid->living[x][y]) {
                living_next = neighbors == 2 || neighbors == 3;
            } else {
                living_next = neighbors == 3;
            }

            grid->living[x][y] = living_next;
        }
    }
}

void read_input(Grid *grid) {
    char input[WIDTH * HEIGHT];
    fgets(input, sizeof(input), stdin);
    input[WIDTH * HEIGHT - 1] = '\0';

    size_t pos = 0;
    for (size_t y = 0; y < HEIGHT; ++y) {
        for (size_t x = 0; x < WIDTH; ++x, ++pos) {
            grid->living[x][y] = input[pos] == '#';
        }
    }
}

int main() {
    Grid grid;

    printf("Initial configuration:\n");
    read_input(&grid);
    print_grid(&grid);

    for (size_t generation = 0; generation < 10; ++generation) {
        next_generation(&grid);
        printf("\nGeneration %u:\n", generation);
        print_grid(&grid);
    }

    return 0;
}